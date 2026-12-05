// Prints the leaves of Silicon's own parse tree for each Viper file named, in source
// order, so that scripts/lint_viper.py can check that what its rules match on is
// what Silicon tokenizes (record 0067, item 17).
//
// Run: $CERASTES_JAVA -Xss128m -cp $SILICON_JAR:build/tools/viper-tokens.jar ViperTokens <file | @list>...
// (@list names a file holding one file name per line)
// Build: scripts/viper_tokens/build.sh
//
// Output, one record per line, fields separated by a tab (text is escaped: \\, \n,
// \r, \t, and a backslash, u and four hex digits for every other control or non-ASCII character):
//   F <file>                                   a file starts
//   E <line> <col> <message>                   a parse error (no leaves follow)
//   W <line> <col> <message>                   a parse warning
//   L <line> <col> <endline> <endcol> <kind> <text>   a leaf; line and column are 1-based,
//                                              lines end at "\n" only, columns count
//                                              code points; the end is exclusive
//   X <message>                                the tool's own check failed
//   V <sha256>                                 first line of the output: the hash of ViperTokens.java that build.sh put into the jar
//   S <line> <col> <kind> <endline> <endcol>   a statement, a clause (requires, ensures, invariant, decreases) or a member starts there
//                                              (kind stmt, block (`if`, `while`, `package`), clause, member; a bare block and `else` do not
//                                              count); the end is that of the last leaf of the node, exclusive
//   R <first> <last>                           the lines strictly between the braces of the body of a function, a predicate or an axiom
//   Z <leaves>                                 the file ends; <leaves> leaves were printed
// kind: kw (a keyword), sym (a symbol), id (an identifier), int (an integer literal),
// raw (the text of a string literal or an annotation key), or other:<class>.
//
// The tool runs Silicon's front end up to and including the parsing phase: the default
// plugins of SiliconFrontend (their beforeParse once per JVM, before the first parse),
// FastParser.parse with expandMacros = false, so a `define` stays a leaf sequence.
// A leaf without a position (an implied token) is skipped; a leaf seen twice at one
// position (a chained comparison's copy) is printed once.  Self-check: every character
// of the file lies in exactly one leaf or in whitespace or a comment (trivia, read by
// the grammar's own rule: space, tab, newline, `//` to the newline, `/* */`), and a
// keyword, symbol or identifier leaf's text is what the leaf displays.

import java.io.PrintStream;
import java.nio.charset.StandardCharsets;
import java.nio.file.Path;
import java.nio.file.Paths;
import java.util.ArrayList;
import java.util.Comparator;
import java.util.HashSet;
import java.util.List;
import java.util.Set;

import scala.collection.Iterator;
import scala.util.Try;

import viper.silicon.SiliconFrontend;
import viper.silver.ast.FilePosition;
import viper.silver.ast.HasLineColumn;
import viper.silver.ast.Position;
import viper.silver.ast.utility.DiskLoader$;
import viper.silver.parser.FastParser;
import viper.silver.parser.PExp;
import viper.silver.parser.PGrouped;
import viper.silver.parser.PAxiom;
import viper.silver.parser.PBracedExp;
import viper.silver.parser.PFunction;
import viper.silver.parser.PIf;
import viper.silver.parser.PPredicate;
import viper.silver.parser.PWhile;
import viper.silver.parser.PPackageWand;
import viper.silver.parser.PIdentifier;
import viper.silver.parser.PIntLit;
import viper.silver.parser.PKeyword;
import viper.silver.parser.PLeaf;
import viper.silver.parser.PAnnotatedStmt;
import viper.silver.parser.PDomainMember;
import viper.silver.parser.PElse;
import viper.silver.parser.PMacroSeqn;
import viper.silver.parser.PSeqn;
import viper.silver.parser.PSpecification;
import viper.silver.parser.PStmt;
import viper.silver.parser.PMember;
import viper.silver.parser.PNode;
import viper.silver.parser.PProgram;
import viper.silver.parser.PRawString;
import viper.silver.parser.PReserved;
import viper.silver.parser.PSymbol;
import viper.silver.reporter.NoopReporter$;
import viper.silver.verifier.ParseError;
import viper.silver.verifier.ParseReport;
import viper.silver.verifier.ParseWarning;

public final class ViperTokens
{
    private static final class Leaf
    {
        int start;
        int end;
        String kind;
        String display;
    }

    private final PrintStream out;
    private final SiliconFrontend frontend;
    private final FastParser parser;
    // the starts of statements, clauses and members of the file being read: {offset, kind}
    private final List<Object[]> starts = new ArrayList<>();
    // the braces of the bodies of functions, predicates and axioms of the file being read: {offset of `{`, offset of `}`}
    private final List<int[]> bodies = new ArrayList<>();

    private ViperTokens(PrintStream out)
    {
        this.out = out;
        ch.qos.logback.classic.Logger logger = viper.silver.logger.ViperStdOutLogger$.MODULE$.apply("viper-tokens", "ERROR").get();
        frontend = new SiliconFrontend(NoopReporter$.MODULE$, logger);
        parser = frontend.fp();
        // the plugins' beforeParse, once per JVM, before the first parse
        if (frontend.plugins().beforeParse("", false).isEmpty())
        {
            throw new IllegalStateException("a plugin's beforeParse failed");
        }
    }

    public static void main(String[] args) throws Exception
    {
        PrintStream out = new PrintStream(new java.io.BufferedOutputStream(System.out, 1 << 16), false, StandardCharsets.UTF_8);
        ViperTokens tool = new ViperTokens(out);
        out.print("V\t" + sourceHash() + "\n");
        int status = 0; // a nonzero status is a failure of the tool itself, never a refusal of a file
        List<String> files = new ArrayList<>();
        for (String arg : args)
        {
            if (arg.startsWith("@"))
            {
                // @list: the file names, one per line (a command line holds too few)
                files.addAll(java.nio.file.Files.readAllLines(Paths.get(arg.substring(1)), StandardCharsets.UTF_8));
            }
            else
            {
                files.add(arg);
            }
        }
        for (String file : files)
        {
            tool.file(file);
        }
        out.flush();
        System.exit(status);
    }

    // the SHA-256 of ViperTokens.java that scripts/viper_tokens/build.sh put into the jar: the check refuses a jar that is not the one of the source in the tree
    private static String sourceHash()
    {
        try (java.io.InputStream in = ViperTokens.class.getResourceAsStream("/viper-tokens.src.sha256"))
        {
            return in == null ? "unknown" : new String(in.readAllBytes(), StandardCharsets.UTF_8).trim();
        }
        catch (java.io.IOException e)
        {
            return "unknown";
        }
    }

    private static String esc(String s)
    {
        StringBuilder b = new StringBuilder();
        for (int i = 0; i < s.length(); ++i)
        {
            char c = s.charAt(i);
            if (c == '\\')
            {
                b.append("\\\\");
            }
            else if (c == '\n')
            {
                b.append("\\n");
            }
            else if (c == '\r')
            {
                b.append("\\r");
            }
            else if (c == '\t')
            {
                b.append("\\t");
            }
            else if (c < 0x20 || c > 0x7e)
            {
                b.append(String.format("\\u%04x", (int) c));
            }
            else
            {
                b.append(c);
            }
        }
        return b.toString();
    }

    // The 1-based line (lines end at "\n") and code-point column of a character offset.
    private static final class Lines
    {
        final String text;
        final List<Integer> starts = new ArrayList<>();

        Lines(String text)
        {
            this.text = text;
            starts.add(0);
            for (int i = 0; i < text.length(); ++i)
            {
                if (text.charAt(i) == '\n')
                {
                    starts.add(i + 1);
                }
            }
        }

        int[] at(int offset)
        {
            int lo = 0;
            int hi = starts.size() - 1;
            while (lo < hi)
            {
                int mid = (lo + hi + 1) >>> 1;
                if (starts.get(mid) <= offset)
                {
                    lo = mid;
                }
                else
                {
                    hi = mid - 1;
                }
            }
            int col = text.codePointCount(starts.get(lo), offset) + 1;
            return new int[] {lo + 1, col};
        }
    }

    private boolean file(String name)
    {
        out.print("F\t" + esc(name) + "\n");
        boolean ok = true;
        try
        {
            Path path = Paths.get(name);
            Try<String> loaded = DiskLoader$.MODULE$.loadContent(path);
            if (loaded.isFailure())
            {
                out.print("E\t0\t0\tcannot read: " + esc(String.valueOf(loaded.failed().get())) + "\n");
                out.print("Z\t0\n");
                return false;
            }
            String text = loaded.get();
            PProgram program = parser.parse(text, path, new scala.Some<>(frontend.plugins()), DiskLoader$.MODULE$, false);
            Lines lines = new Lines(text);
            scala.collection.Iterator<ParseReport> reports = program.errors().iterator();
            boolean failed = false;
            while (reports.hasNext())
            {
                ParseReport r = reports.next();
                String kind = r instanceof ParseWarning ? "W" : "E";
                if (!(r instanceof ParseWarning))
                {
                    failed = true;
                }
                int line = 0;
                int col = 0;
                String msg0 = "";
                Position p = r.pos();
                if (p instanceof HasLineColumn)
                {
                    // Silicon's own numbering (a lone "\r" ends a line there)
                    line = ((HasLineColumn) p).line();
                    col = ((HasLineColumn) p).column();
                }
                else if (p != null)
                {
                    msg0 = " [position " + p.getClass().getName() + " " + p + "]";
                }
                String msg = (r instanceof ParseError ? ((ParseError) r).message() : ((ParseWarning) r).message()) + msg0;
                out.print(kind + "\t" + line + "\t" + col + "\t" + esc(msg) + "\n");
            }
            if (failed)
            {
                out.print("Z\t0\n");
                return false;
            }
            scala.collection.Seq<Object> offs = program.offsets();
            String raw = program.rawProgram();
            if (!text.equals(raw))
            {
                out.print("X\tthe parser's text differs from the file's\n");
                ok = false;
            }
            List<Leaf> leaves = new ArrayList<>();
            Set<String> seen = new HashSet<>();
            starts.clear();
            bodies.clear();
            // the members of this file only: an import's members have the imported file's positions
            Iterator<PMember> members = program.members().iterator();
            while (members.hasNext())
            {
                collect(members.next(), offs, raw, leaves, seen);
            }
            for (Object[] st : starts)
            {
                int end = -1;
                for (int k = (Integer) st[2]; k < (Integer) st[3]; ++k)
                {
                    end = Math.max(end, leaves.get(k).end);
                }
                st[4] = end;
            }
            leaves.sort(Comparator.<Leaf>comparingInt(l -> l.start).thenComparingInt(l -> l.end));
            ok &= selfCheck(raw, leaves);
            for (Leaf l : leaves)
            {
                int[] a = lines.at(l.start);
                int[] b = lines.at(l.end);
                out.print("L\t" + a[0] + "\t" + a[1] + "\t" + b[0] + "\t" + b[1] + "\t" + l.kind + "\t" + esc(raw.substring(l.start, l.end)) + "\n");
            }
            starts.sort(Comparator.<Object[]>comparingInt(a -> (Integer) a[0]));
            Set<Integer> startSeen = new HashSet<>();
            for (Object[] st : starts)
            {
                if (startSeen.add((Integer) st[0]))
                {
                    int[] a = lines.at((Integer) st[0]);
                    int[] b = (Integer) st[4] >= 0 ? lines.at((Integer) st[4]) : a;
                    out.print("S\t" + a[0] + "\t" + a[1] + "\t" + st[1] + "\t" + b[0] + "\t" + b[1] + "\n");
                }
            }
            for (int[] bd : bodies)
            {
                int first = lines.at(bd[0])[0] + 1;
                int last = lines.at(bd[1])[0] - 1;
                if (first <= last)
                {
                    out.print("R\t" + first + "\t" + last + "\n");
                }
            }
            out.print("Z\t" + leaves.size() + "\n");
        }
        catch (Throwable t)
        {
            out.print("E\t0\t0\tthe tool failed: " + esc(t.toString()) + "\n");
            out.print("Z\t0\n");
            ok = false;
        }
        return ok;
    }

    private static int offsetOf(Position p, scala.collection.Seq<Object> offs)
    {
        if (!(p instanceof FilePosition))
        {
            return -1;
        }
        FilePosition fp = (FilePosition) p;
        return ((Integer) offs.apply(fp.line() - 1)) + fp.column() - 1;
    }

    private void collect(PNode node, scala.collection.Seq<Object> offs, String raw, List<Leaf> leaves, Set<String> seen)
    {
        String start = start(node);
        Object[] rec = null;
        if (start != null)
        {
            int at = offsetOf(node.pos()._1(), offs);
            if (at >= 0)
            {
                // {offset, kind, first leaf index, one past the last leaf index, end offset}
                rec = new Object[] {at, start, leaves.size(), 0, 0};
                starts.add(rec);
            }
        }
        scala.Option<?> body = null;
        if (node instanceof PFunction)
        {
            body = ((PFunction) node).body();
        }
        else if (node instanceof PPredicate)
        {
            body = ((PPredicate) node).body();
        }
        else if (node instanceof PAxiom)
        {
            body = scala.Some.apply(((PAxiom) node).exp());
        }
        if (body != null && body.isDefined())
        {
            PGrouped<?, ?> g = ((PBracedExp) body.get()).e();
            int l = offsetOf(g.l().pos()._1(), offs);
            int r = offsetOf(g.r().pos()._1(), offs);
            if (l >= 0 && r >= 0)
            {
                bodies.add(new int[] {l, r});
            }
        }
        collectInner(node, offs, raw, leaves, seen);
        if (rec != null)
        {
            rec[3] = leaves.size();
        }
    }

    // the kind of start a node is: stmt (a simple statement), block (an `if` or `while`, a package with its proof script), clause or member; null for any other node
    private static String start(PNode node)
    {
        String start = null;
        if (node instanceof PMember || node instanceof PDomainMember)
        {
            start = "member";
        }
        else if (node instanceof PSpecification) // `decreases` too: the plugin builds a PSpecification around its PDecreasesClause
        {
            start = "clause";
        }
        else if (node instanceof PStmt && !(node instanceof PSeqn) && !(node instanceof PMacroSeqn) && !(node instanceof PElse)
                 && !(node instanceof PAnnotatedStmt))
        {
            start = node instanceof PIf || node instanceof PWhile || node instanceof PPackageWand ? "block" : "stmt";
        }
        return start;
    }

    private void collectInner(PNode node, scala.collection.Seq<Object> offs, String raw, List<Leaf> leaves, Set<String> seen)
    {
        if (node instanceof PLeaf)
        {
            scala.Tuple2<Position, Position> pos = node.pos();
            int s = offsetOf(pos._1(), offs);
            int e = offsetOf(pos._2(), offs);
            if (s < 0 || e < 0)
            {
                return; // an implied token
            }
            if (!seen.add(s + ":" + e))
            {
                return; // a copy at the same position
            }
            Leaf l = new Leaf();
            l.start = s;
            l.end = e;
            if (node instanceof PReserved)
            {
                Object rs = ((PReserved<?>) node).rs();
                l.kind = rs instanceof PKeyword ? "kw" : rs instanceof PSymbol ? "sym" : "other:" + rs.getClass().getName();
            }
            else if (node instanceof PIdentifier)
            {
                l.kind = "id";
            }
            else if (node instanceof PIntLit)
            {
                l.kind = "int";
            }
            else if (node instanceof PRawString)
            {
                l.kind = "raw";
            }
            else
            {
                l.kind = "other:" + node.getClass().getName();
            }
            l.display = node instanceof PReserved || node instanceof PIdentifier ? ((PLeaf) node).display() : null;
            leaves.add(l);
            return;
        }
        if (node instanceof PExp)
        {
            // the parentheses around an expression are kept in its `brackets` field, not as
            // children (FastParser.atomParen); an inner pair of `((e))` is overwritten
            scala.Option<?> b = ((PExp) node).brackets();
            if (b.isDefined())
            {
                PGrouped<?, ?> g = (PGrouped<?, ?>) b.get();
                collect(g.l(), offs, raw, leaves, seen);
                collect(g.r(), offs, raw, leaves, seen);
            }
        }
        Iterator<PNode> it = node.subnodes();
        while (it.hasNext())
        {
            collect(it.next(), offs, raw, leaves, seen);
        }
    }

    // Every character lies in exactly one leaf or in trivia; a leaf is what it displays.
    // The one exception is made good here: the parser keeps only the outermost pair of
    // `((e))` (see collect), so a `(` or `)` between two leaves, outside a comment, is a
    // leaf of kind sym; it is added to `leaves`.
    private boolean selfCheck(String raw, List<Leaf> leaves)
    {
        boolean ok = true;
        int at = 0;
        List<Leaf> all = new ArrayList<>();
        for (Leaf l : leaves)
        {
            if (l.start < at)
            {
                out.print("X\toverlapping leaves at offset " + l.start + "\n");
                ok = false;
            }
            else
            {
                ok &= gap(raw, at, l.start, all);
            }
            if (l.end <= l.start || l.end > raw.length())
            {
                out.print("X\tempty or outsized leaf at offset " + l.start + "\n");
                ok = false;
            }
            else if (l.display != null && !raw.substring(l.start, l.end).equals(l.display))
            {
                out.print("X\ta leaf's text differs from its display at offset " + l.start + ": " + esc(raw.substring(l.start, l.end)) + " against " + esc(l.display) + "\n");
                ok = false;
            }
            all.add(l);
            at = Math.max(at, l.end);
        }
        ok &= gap(raw, at, raw.length(), all);
        leaves.clear();
        leaves.addAll(all);
        return ok;
    }

    // raw[from, to) is whitespace and comments, by the grammar's own rule
    // (FastParser.scala: (blockComment | lineComment | space | newline).rep), and
    // parentheses, which are added to `into` as leaves.
    private boolean gap(String raw, int from, int to, List<Leaf> into)
    {
        int i = from;
        while (i < to)
        {
            char c = raw.charAt(i);
            if (c == ' ' || c == '\t' || c == '\n' || c == '\r')
            {
                ++i;
            }
            else if (raw.startsWith("//", i))
            {
                int j = raw.indexOf('\n', i);
                i = j < 0 ? raw.length() : j + 1;
            }
            else if (raw.startsWith("/*", i))
            {
                int j = raw.indexOf("*/", i + 2);
                if (j < 0)
                {
                    break;
                }
                i = j + 2;
            }
            else if (c == '(' || c == ')')
            {
                Leaf l = new Leaf();
                l.start = i;
                l.end = i + 1;
                l.kind = "sym";
                l.display = String.valueOf(c);
                into.add(l);
                ++i;
            }
            else
            {
                break;
            }
        }
        if (i != to)
        {
            out.print("X\ttext outside every leaf, whitespace and comment at offset " + i + ": " + esc(raw.substring(i, Math.min(to, i + 40))) + "\n");
            return false;
        }
        return true;
    }
}

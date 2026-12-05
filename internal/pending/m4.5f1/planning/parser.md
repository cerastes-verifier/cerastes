# M4.5f1 planning survey: the pinned Silicon parser, for the lint's token-level check (2026-12-05)

A read-only survey by an Explore or Plan agent of the planning session of M4.5f1, saved verbatim (the agent's final report). Claims tagged [read] were read by the agent at the cited lines; [inferred] ones were not run.

**Report: what the pinned Silicon parser exposes, and how the lint and Silicon are run today**

Silver lives under `third_party/silicon/silver/src/main/scala/viper/silver`; I call that `S/` below. I read files only and ran no builds.

## 1. The parser API

**Entry point.** It is a **class**, not an object. [read] `S/parser/FastParser.scala:204`:
```
class FastParser {
  def parse(s: String, f: Path, plugins: Option[SilverPluginManager] = None, loader: FileLoader = DiskLoader, expandMacros: Boolean = true) = {
```
- The return type is inferred, so it is a `PProgram`. [read] `FastParser.scala:204-221`.
- It calls `RecParser(file, data, false).parses(s)` and then `MacroExpander.expandDefines(program)` if `expandMacros`. [read] `FastParser.scala:215-221`.
- The single-file parse is `def parseFile(file: Path, s: String): PProgram` (`FastParser.scala:984`). It runs `fastparse.parse(s, entireProgram(_))`; `entireProgram` is `P(Start ~ programDecl ~ End)` (`:981`).

**Parse errors.** They are not thrown. [read] `FastParser.scala:1011-1055`: on failure it re-parses member by member and builds `ParseError(msg, pos)` entries. It returns `PProgram(Nil, members)(pos, errors ++ warnings, Nil, "")`.
- Errors are read from `program.errors: Seq[ParseReport]`, which is `localErrors ++ imported.flatMap(_.errors)` (`S/parser/ParseAst.scala:1623-1636`).
- `ParseError` and `ParseWarning` come from `viper.silver.verifier`. Imported files that fail give `PProgram.error(...)` (`ParseAst.scala:1654`; `FastParser.scala:274-344`).
- SilFrontend treats a result as success iff `result.errors.forall(_.isInstanceOf[ParseWarning])` (`S/frontend/SilFrontend.scala:345`).

**Parser state and usage.** The parser is stateful: it keeps `_file`, `_line_offset` and `_warnings` as `var`s (`FastParser.scala:365-372`), so use one instance per parse. [read]
- SilFrontend does `protected val fp = new FastParser()` (`SilFrontend.scala:139`).
- Plugins register their grammar extensions into this same `fp` (`ParserExtension`). A bare `new FastParser().parse(...)` therefore parses with **no plugins**. [inferred from `TerminationPlugin.scala:60-67` and `SilverPluginManager.scala:83-86`]

**Lexical rules, all in `FastParser.scala`.** [read]
| Rule | Line |
|---|---|
| `blockComment`: `"/*" ~ (!StringIn("*/") ~ AnyChar).rep ~ "*/"` | 33 |
| `lineComment`: `"//" ~ CharsWhile(_ != '\n').? ~ ("\n" \| End)` | 38 |
| `space` = `" " \| "\t"`; `newline` = `"\r\n" \| "\n" \| "\r"` | 44-45 |
| whitespace = `(blockComment \| lineComment \| space \| newline).rep` | 47-50 (repeated at 358-361) |
| `identStarts` = `A-Z a-z $ _`; `identContinues` adds `0-9` | 52-53 |
| `identifier` = `identStarts ~~ identContinues.repX` | 462 |
| `ident` = identifier not in `keywords` | 466 |
| `keywords` = `basicKeywords \| ParserExtension.extendedKeywords` | 375 |
| `stringLiteral` = `CharsWhile(_ != '"')` between quotes (no escapes; may span lines) | 444 |
| `annotation` = `@` ~~ `annotationIdentifier` ~ `argList(stringLiteral)`; the identifier may contain `.` | 446, 464 |
| `strInteger` = `CharIn("0-9").repX(1).!./`, with no look-ahead (so `0inhale` is `0` then `inhale`) | 458, 460 |
| keyword token: `s.! ~~ !identContinues` (`reservedKw`) | 61, 388 |

- The `\r` behaviour differs from the lint's. A line comment ends only at `\n`, but a lone `\r` is a `newline` in whitespace. [read]
- `PComment`, `PSpace` and `PNewLine` are trivia nodes (`ParseAst.scala:1766-1786`). Trivia is not part of the AST children.

**Macros and imports.**
- Imports are resolved inside `parse`, recursively through `RecParser.parses`, and merged into `PProgram.imported`. [read] `FastParser.scala:227-262`
- Local imports are loaded through `loader`. Standard imports (`import <...>`) come from the jar resources under `S/../resources/import` (`adt`, `decreases`, `predicateinstance`). [read] `FastParser.scala:267-345`
- `PProgram.macros` is `members.collect { case m: PDefine => m }` (`ParseAst.scala:1627`).
- `MacroExpander.expandDefines(p: PProgram): PProgram` (`S/parser/MacroExpander.scala:25`) runs at the end of `parse` when `expandMacros = true`.
- To keep `define` visible, call `parse(..., expandMacros = false)`. SilFrontend exposes this as `parsingInner(input, expandMacros: Boolean)` (`SilFrontend.scala:340`). [read] The expanded program replaces uses of the macro. Whether the `PDefine` member itself is dropped after expansion I did not verify. [inferred; I did not read the rest of `MacroExpander`]

## 2. The parse AST

All of it is in `S/parser/ParseAst.scala` (1786 lines) and `S/parser/ParseAstKeyword.scala`. [read]

**Root and iteration.**
- `trait PNode extends Where with Product with Rewritable with HasExtraValList` (`:33`).
- Children: `def subnodes: Iterator[PNode]` (`:56`), built from `PNode.children` and `PNode.nodes` (`:151-167`), which use `productIterator` and descend through `Option`, `Seq` and `Either`.
- Also on `PNode`: `visit(f: PartialFunction[PNode, Unit])` (`:73`), `deepCollect[A](f: PartialFunction[PNode, A]): Seq[A]` (`:92`), `shallowCollect`, `reduceTree` and `reduceWithContext`.
- `getParent` exists, and `initProperties()` (`:121`) sets parents. SilFrontend calls `result.initProperties()` after a successful parse (`SilFrontend.scala:346-349`).

**Positions.** Every node has a second parameter list `(val pos: (Position, Position))`, a start and an end. The parser fills it with `FilePosition(file, vline, col)` (`S/ast/Position.scala:148`, fields `line`/`column`). [read]
- It is built by `.pos` (`FastParser.scala:76-87`).
- Line and column are from `lineCol.getPos(index)`.
- `PProgram` also carries `offsets` (line start offsets) and `rawProgram: String` (`ParseAst.scala:1623-1628`).

**Node classes (line numbers in `ParseAst.scala`).** [read]
- `PProgram` (1623): `imported`, `members`, plus `imports`, `macros`, `domains`, `fields`, `functions`, `predicates`, `methods`, `extensions`, `errors`.
- `PImport(annotations, imprt, file: PStringLiteral)` (1658).
- `PDefine(annotations, define, idndef, parameters, inner)` (1674), extending `PSingleMember with PStmt`. `PDefineParam` (1666), `PDefineInner` (1670).
- `PDomain` (1676), `PDomainFunction` (1688), `PAxiom(annotations, axiom, idndef: Option[PIdnDef], exp: PBracedExp)` (1694), `PFields` (1703).
- `PMethod(..., pres, posts, body: Option[PSeqn])` (1728). A bodyless method has `body == None`.
- `PFunction(..., body: Option[PBracedExp])` (1718). Bodyless means `None`.
- `PPredicate(..., body: Option[PBracedExp])` (1722). Abstract means `None`.
- `PSpecification(k, e)` (1716) covers requires, ensures and invariant.
- Statements:
  - `PInhale` (1469), `PAssume` (1467), `PExhale` (1463), `PAssert` (1465)
  - `PFold` (1455), `PUnfold` (1457), `PPackageWand` (1459), `PApplyWand` (1461)
  - `PLabel` (1485), `PGoto` (1487)
  - `PQuasihavoc` (1496), `PQuasihavocall` (1498)
  - `PSeqn` (1445), `PMacroSeqn` (1453), `PAnnotatedStmt` (1443)
- Expressions:
  - `PNewExp(keyword: PKw.New, fields: PGrouped.Paren[Either[PSym.Star, ...]])` (1501)
  - `PWildcard(keyword: PKw.Wildcard)` (1181)
  - `PMagicWandExp` (1009)
  - `PInhaleExhaleExp(l, in, c, ex, r)` (1161)
  - `PForPerm` (1127)
  - `POldExp(op, label: Option[PGrouped[PSym.Bracket, Either[PKw.Lhs, PIdnRef[PLabel]]]], e)` (1219)
  - `PUnfolding` (1072), `PApplying` (1078), `PAsserting` (1084)
  - `PLet` (1143)
  - `PAnnotatedExp` (647)
  - `PIntLit`: its class is not at a line I saw; it is used at `FastParser.scala:460`.
- Annotations and strings: `PAnnotation(at, key: PRawString, values: PGrouped.Paren[PDelimited[PStringLiteral, PSym.Comma]])` (1741), `PRawString(str)` (1744), `PStringLiteral(grouped)` (1749).
- Keywords and symbols are nodes too: `PReserved[T](rs: T)(pos)` (`ParseAstKeyword.scala:17`). Examples: `PKw.Inhale` (219), `PKw.Assume` (229), `PKw.Goto` (235), `PKw.Quasihavoc` (237), `PKw.Wildcard` (252), `PKw.Define` (153), `PKw.Forperm` (194), `PKw.New` (196). So a keyword token has its own position.
- Extension base: `trait PExtender extends PNode` (~1755).

## 3. Plugins

- The termination plugin parses `decreases`. `TerminationPlugin.beforeParse` calls `ParserExtension.addNewKeywords(Set(PDecreasesKeyword))` and adds `decreases(_)` to the pre, post and invariant condition parsers (`S/plugin/standard/termination/TerminationPlugin.scala:60-68`). [read]
  - The grammar is at `:48-54`: `decreases (exp (, exp)*)? (if exp)?`, `decreases _ (if exp)?`, `decreases *`.
  - **The plugin must be loaded for `decreases` to parse.** It is not a core keyword, so without the plugin `decreases` is an ordinary identifier. [inferred]
- Default plugin list: `SilFrontend.scala:127-132` has `AdtPlugin`, `TerminationPlugin`, `PredicateInstancePlugin`, `RefutePlugin`. [read]
  - `resetPlugins()` (`:64-91`) builds the list. Smoke detection and refute come first if enabled. Defaults follow unless `--disableDefaultPlugins`. Then `--plugin` classes are appended.
  - The default list is also used to build the initial manager (`:142-145`).
  - Plugins are resolved reflectively, with the constructor `(reporter, logger, cmdArgs, fp)` (`SilverPluginManager.scala:80-95, 131-156`), and they use `fp.ParserExtension`.
- P-nodes added by plugins [read]:
  - termination (`TerminationPASTExtension.scala`): `PDecreasesClause` (21), `PDecreasesTuple` (33), `PDecreasesWildcard` (47), `PDecreasesStar` (60)
  - `PPredicateInstance` (`PredicateInstancePASTExtension.scala:21`)
  - `PRefute` (`RefutePASTExtension.scala:16`)
  - `PUnreachable` (`UnreachablePASTExtension.scala:15`)
  - ADT: `PAdt` (`AdtPASTExtension.scala:24`), `PAdtConstructor` (111), `PAdtType` (188), and others
  - SIF: `PLowExp` and related (`plugin/sif/SIFPAstExtensions.scala`), not default
- Plugin hooks exist: `beforeParse`, `beforeResolve` and `beforeTranslate` (`SilverPluginManager.scala:42-48`).
  - `beforeResolve` of the termination plugin rewrites the AST (`TerminationPlugin.scala:75+`).
  - A parse-only tool should call `parse` only, not `beforeResolve`, so it sees the raw P-nodes.

## 4. Existing command-line options

- `SilFrontEndConfig.scala` (capital E in `Front`**E**`nd`) [read]:
  - `val parseOnly = opt[Boolean]("parseOnly", descr = "Exit right after parsing the program", hidden = true)` at `:30`, wired into `def exit: Boolean = _printHelp || parseOnly...` at `:28`.
  - **It does not parse at all.** `SilFrontend.prepare` returns false when `_config.exit` is true (`SilFrontend.scala:179-182`), before `reset` and `runAllPhases`. The only `parseOnly` uses are those two. [inferred] So it is a no-op that prints nothing.
  - `ideModeAdvanced` (`:79`), `disableDefaultPlugins` (`:94`), `plugin` (`:101`), `disableTerminationPlugin` (`:127`), `disableAdtPlugin` (`:135`), `enableSmokeDetection` (`:87`), `ignoreFile` (`:64`).
- `Config.scala:628`: `printTranslatedProgram` ("Print the final program that is going to be verified to stdout"). It is used only in `DefaultMainVerifier.scala:202`, so it prints at verification time. [read]
- I found **no** switch that parses or type-checks and stops, and none that prints the parse AST. [inferred from my greps]
- `Frontend` has `runOnly(phase)` and `runTo(phase)` (`S/../frontend/Frontend.scala:69-92`), usable programmatically (see part 5). [read]

## 5. The build

- `scripts/bootstrap.sh` builds Silicon with sbt. [read] `JDK_FORMULA=openjdk@17` and `SBT_VERSION=2.0.10` are at the top of the script, and it uses `build/tools/sbt-2.0.10`. I did not read the sbt invocation lines.
- `third_party/silicon/build.sbt:67-68`: `assembly / assemblyJarName := "silicon.jar"`, `mainClass := Some("viper.silicon.SiliconRunner")`. The `sbt-assembly` 1.0.0 plugin is in `project/plugins.sbt`; `sbt.version=1.6.2` is in `project/build.properties`. [read]
- `build/env.sh` (generated) [read]:
  - `CERASTES_JAVA=/usr/lib/jvm/java-17-openjdk-amd64/bin/java`
  - `SILICON_JAR=.../third_party/silicon/target/scala-2.13/silicon.jar`
  - `Z3_EXE=.../build/tools/z3-4.16.0-x64-glibc-2.39/bin/z3`
  - The jar is not under `build/tools`.
- The Scala version is `ThisBuild / scalaVersion := "2.13.18"` (`silver/build.sbt:10`). [read]
- The fat jar contains scala-library and fastparse. [read] `unzip -l` shows `fastparse/package$.class` and Scala library classes. So `java -cp silicon.jar:tool.jar Tool` works. [inferred]
- On this machine:
  - `javac` exists beside `java`. `ls /usr/lib/jvm/java-17-openjdk-amd64/bin` shows `javac`, `jar` and `jshell`. [read]
  - `which` finds only `/usr/bin/java` and `/usr/bin/javac`. There is no `scalac`, `scala`, `scala-cli` or `sbt` on PATH. [read]
  - The coursier cache `~/.cache/coursier/v1/https/repo1.maven.org/maven2/org/scala-lang/` has `scala-compiler-2.13.18.jar`, `scala-library-2.13.18.jar` and `scala-reflect-2.13.18.jar`, plus jline 3.29.0 and jna 5.8.0.
  - `~/.sbt/boot/scala-2.12.15` holds the 2.12.15 compiler for sbt itself.
  - `~/.ivy2` is empty.
  - Running `scala.tools.nsc.Main` with those jars would give a Scala compiler. I did not check for scala-asm or other dependencies. [inferred]
  - `build/tools/sbt-2.0.10` also exists. Whether it works offline I did not test.
- Calling this from **Java** is awkward. It needs Scala default arguments (`parse$default$3` and so on), `Option` and `Path`, and the Scala `PProgram` collections. Java can still call `new FastParser()` and `parse(s, path, Option, loader, true)`. [inferred] A Scala tool compiled with the 2.13.18 compiler is the cleaner route.

## 6. How the lint and Silicon are invoked

- `scripts/check.sh` [read]:
  - `:102` `python3 scripts/lint_viper.py` (step "viper lint": the Viper the tests left in `build/vpr`).
  - `:121` `python3 scripts/lint_viper.py build/vir-selftest/*.vpr` (the VIR self-test files).
  - `:88` `python3 scripts/test_lint_viper.py` is a self-test.
  - `rm -rf build/vir-selftest; mkdir -p build/vir-selftest` precedes the VIR step.
- File counts:
  - `find tests/viper-smoke -name '*.vpr' | wc -l` gives **995**.
  - `build/vpr` and `build/vir-selftest` are empty or absent now (0 files). [read]
  - The default lint directory is `build/vpr`, where `scripts/run_tests.py` puts the emitted Viper (`lint_viper.py:10`). The VIR files go to `build/vir-selftest`. There is a `.map` sidecar per `.vpr` (`MAP_SUFFIX`).
- How Silicon is run [read]:
  - `scripts/run_tests.py:2498-2503`, `silicon_command`: `[CERASTES_JAVA, "-Xss128m", "-jar", SILICON_JAR, "--z3Exe", Z3_EXE, "--numberOfErrorsToReport", "0", "--numberOfParallelVerifiers", str(min(cpu_count, SILICON_PROVER_CAP=16)), path]`.
  - `src/driver/silicon.cpp:134-144` builds the same vector with `silicon_prover_count(hardware_concurrency())`.
  - `scripts/viper_mutate.py:86`: `JVM_OPTS = ["-XX:TieredStopAtLevel=1", "-XX:+UseSerialGC"]`. `:401` runs `[java, *JVM_OPTS, "-Xss128m", "-jar", SILICON_JAR, "--z3Exe", ..., "--numberOfErrorsToReport", "0", "--numberOfParallelVerifiers", "1", path]`. `--plain-jvm` (`:710`) drops `JVM_OPTS`.
  - A parse-only tool should use `-Xss128m` too, since the parser is deeply recursive. [inferred]

## 7. The lint's lexical gates (`scripts/lint_viper.py`)

All of these are in `lint_viper.py`. [read]

- Constants:
  - `STRING_OR_ANNOTATION_RE = re.compile(r'["@]')` at `:275`
  - `DIGIT_GLUED_RE = ...(?<![A-Za-z0-9_$'])[0-9]+[A-Za-z_$]` at `:279`
  - `DEFINE_WORD_RE` at `:280`
  - `BRACKET_ALLOWED_RE` at `:269`, which allows only `old[label]` and a `forperm`'s `[r.f]`
- The checks all sit inline inside `lint_vpr` (def at `:12792`); there are no separate functions. Raw lines (`text.split("\n")`):
  - `:12933` `\r` in the line.
  - `:12935` `/*` or `*/` in the line.
  - `:12938` `"` or `@` on a line that does not start with `//` after spaces and tabs.
- The same function, on `src.code`:
  - `:12944` any `[` left after `BRACKET_ALLOWED_RE.sub`. This is the inhale-exhale rule, 0067 item 15 (a).
  - `:12949` a digit glued to an identifier start.
  - `:12952` the `define` token.
  - The `import` check is at `:12957`.
- `read_raw(path: Path) -> str` (`:13431`) opens with `newline=""`, so a lone `\r` is not translated.
- `lint_file(path: Path) -> list[str]` (`:13437`) reads the `.vpr` raw and its `.map` sidecar, then calls `lint_vpr(text, map_text, str(path), str(mapf))`. `main` is at `:13447`.

**Splitting code from comments.** `split_source(text: str) -> Source` (`:326`) splits on `"\n"` only. For each line it scans left to right.
- Inside a block (`in_block`) it looks for `*/` and blanks the block to one space.
- Otherwise `//` ends the code and the rest of the line becomes the comment.
- `/*` starts a block (`:349`).
- Anything else is appended to the code.
- It does not know strings or annotations, and it pairs `/*` and `*/` its own way. The gates above refuse the inputs where its reading and Silicon's could differ.

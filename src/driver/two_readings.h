// Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// The two readings of a program are the same tokens (decision 0011 item 4, "No annotation that changes the program beside it").
// `cerastes verify` preprocesses the program twice with the front end's own preprocessor and the run's own options: the annotated
// reading (as it is verified) and the erased one (no cerastes attribute is registered, so <cerastes.h> takes the branch it takes for
// another compiler).  EDG runs once in a process, so each reading is this executable run again in the hidden preprocess mode.  No
// EDG headers.
#pragma once

#include <sys/types.h>

#include <chrono>
#include <functional>
#include <map>
#include <optional>
#include <set>
#include <string>
#include <vector>

namespace cerastes {

struct IncludeFacts;
// Every name of the program with its `braced_name` bits (verify_config.h)
using BracedNames = std::map<std::string, unsigned, std::less<>>;

// The hidden command: `cerastes --cerastes_preprocess annotated|erased <EDG arguments>`; it adds --separate_pp_tokens.
constexpr const char kPreprocessCommand[] {"--cerastes_preprocess"};
constexpr const char kAnnotatedReading[] {"annotated"};
constexpr const char kErasedReading[] {"erased"};

// Where the two readings part, or why they cannot be compared.
struct ReadingDifference
{
    std::string file;        // "" when there is no position
    unsigned long line {0U}; // 0 when there is none
    std::string token;       // the annotated reading's token there, "" when it has none (for the caret)
    std::string what;        // a clause for the diagnostic
    // the two tokens that differ are both string literals: `__DATE__` and `__TIME__` differ by the clock of the two runs
    bool literals {false};
    // a finding of evaluation_mode_findings that is refused as `ambiguous_source_text`, not as `unsupported_expression`
    bool ambiguous_text {false};
    // the column of the caret, where the token alone does not say it
    size_t column {std::string::npos};
};

// Compares two outputs of the preprocess-only mode: the annotated reading with what <cerastes.h>'s macros add taken away (the
// attribute groups, the `;` of CERASTES_LEMMA, the first operand of cerastes_unfolding) against the erased reading (with the
// guard declaration of `header`, <cerastes.h>, and the groups written by hand taken away).  Also the erased reading may read no
// file that the annotated one does not.  Nothing: they are the same.
std::optional<ReadingDifference> compare_readings(const std::string& annotated, const std::string& erased,
                                                  bool cplusplus, const std::string& header);

// Record 0074, item 18, "An operator and its operand stand in one system file": the first `_Pragma` of the annotated
// reading that does not stand, with its operand `(`, one string literal, `)`, in one file that `system_file` takes for a
// system file (it is asked the name that the output gives; a file without a name is none).  The position is that of the
// first of the four in a file that is not a system file, else the `_Pragma`'s.  Nothing: every operator does.  A text that
// cannot be split is reported too.
std::optional<ReadingDifference> split_pragma_operator(const std::string& annotated, bool cplusplus,
                                                       const std::function<bool(const std::string&)>& system_file);

// Record 0020, the amendment of 2026-12-26, item 4: what in a verified file another compiler may evaluate differently from the
// front end in an operand that is only measured or folded.  In the annotated reading, at a token of a file that `system_file`
// does not take for a system file (as above): a query of the evaluation mode (an identifier that holds `constant_evaluated`, a
// name of the closed list, the keyword `consteval`); in C++ an integer literal above 2^63 - 1 without a `u` that g++ types as
// signed (record 0084, question 2038; `ambiguous_text`); and, in C++, a statement expression that holds a statement (`(` directly
// followed by `{` whose matching `}` is directly followed by `)`, and a `;` or a keyword that begins a statement inside).  One report a line, the first in the order of the output;
// `what` is the whole clause of the diagnostic.  A text that cannot be split is reported too.
std::vector<ReadingDifference> evaluation_mode_findings(const std::string& annotated, bool cplusplus,
                                                        const std::function<bool(const std::string&)>& system_file);

// Record 0084 C7 (v): of a value made by an empty braced list the front end keeps the resulting type alone, no name of what
// stands in front of the braces.  In the annotated reading of a C++ program, every `{` directly followed by `}` in a file
// that is no system file: what stands in front is nothing that names a type, a class, enumeration or namespace head, a
// declarator, or a name that `names` (the back end's, verify_config.h) shows to be harmless.  Everything else is reported, one
// report a line, at the name.  A text that cannot be split is reported too.
std::vector<ReadingDifference> empty_braces_findings(const std::string& annotated, const BracedNames& names,
                                                     const std::function<bool(const std::string&)>& system_file);

// What a file of an output is to record 0076 items 25 and 26 (S18): the primary file, a user header, or a protected file (0011 item 4)
enum class IncludeKind
{
    primary,
    user_header,
    protected_file
};

// What the annotated reading shows of the includes of a run.  "The last include" is where the output last returns to the primary
// file from a file that opened a user header, directly or through other files.
struct IncludeStream
{
    unsigned long return_line {
        0U}; // the primary file's line that the output names there, the include's line plus one (0: none)
    unsigned long own_line {0U}; // the line of the first token of the primary file before that return (0: none)
    bool unfinished {
        false}; // at that return, brackets are open or closed by another kind, or the last token ends nothing
    bool continued {false}; // at that return, the last token is a `}` that the token after it can continue
    // where `unfinished` or `continued` is true, for the report: what ends open, and the file and line of the output that shows it
    std::string end_what;
    std::string end_file;
    unsigned long end_line {0U};
    std::set<std::string> hash_files; // the files, as the output names them, that hold a `#` inside a line
    std::set<std::string> files;      // every file that the output names
};

// Nothing when the text cannot be split, its line markers cannot be followed, or `kind` knows a file of it not.
std::optional<IncludeStream> include_stream(const std::string& annotated, bool cplusplus,
                                            const std::function<std::optional<IncludeKind>(const std::string&)>& kind);

// Decision 0011, amendment of 2026-12-28, "a user's header that the front end passed by" (questions 2129 and 2140): where the
// command line has a user `-I`, the program is read a third time, erased (as a compiler reads it), with the user's directories
// first, as compilers have them.  The chain: the run is the annotated reading; compare_readings compares it with the erased one;
// compare_user_first compares that with the erased one in the compilers' order (run = annotated ~ erased = erased with the user's
// directories first), and refuses a file that only the third reading opens.
//
// The words of the third reading.  `driver` is the run's command line before the user's `-I` and macro options.  Each directory of
// `user_dirs`, in order, stands before the driver's first include option; one that is a directory of `platform_dirs` (by device
// and inode, as the compilers compare them) is left out, as gcc and clang drop it.  A driver option for a directory that the user names is taken out: the front end
// drops an `-I` that repeats a system directory, so the user's would not stand first.  A directory whose name the front end would
// shorten to another one (`link/..`) is written canonical.
std::vector<std::string> user_directories_first(const std::vector<std::string>& driver,
                                                const std::vector<std::string>& user_dirs,
                                                const std::vector<std::string>& platform_dirs);

// Why the driver does not take `-I<dir>`, or nothing: a path that exists and is no directory (a header map to clang), `=<dir>`
// (the sysroot to gcc), and a name with a byte that is not printable ASCII (the front end writes such a byte in a line marker as
// three digits without a backslash, so that the name cannot be told from another).  The names meant are those that a command
// line hands to the front end: the user's, and the canonical one where user_directories_first writes it (`link/..`); the user's
// spelling cannot be kept there, since the front end would shorten it textually.  A directory that does not exist is taken, and ignored by the front end.
std::optional<std::string> include_directory_refusal(const std::string& dir);

// Why the driver does not take a directory of `user_dirs`, or nothing: `driver` (the run's command line before the user's
// options) does not name it and it holds a stdarg.h (a compiler's private directory, which that compiler drops from `-I`) or a
// stdc-predef.h (gcc reads it through `-I` before the program's first line, which no reading of the front end does).
std::optional<std::string> private_directory_refusal(const std::vector<std::string>& driver,
                                                     const std::vector<std::string>& user_dirs);

// Where the erased reading (`erased`) and the erased reading with the user's directories first (`user_first`) part, over the
// whole token sequences, nothing taken away; where they do not part, the first file that `user_first` opens and the run
// (`annotated`) did not, by name, by canonical path or by its bytes; nothing: neither.  `own_file` says which files of an output
// are the program's own text: the report stands there, at the token or at the `#include` line that reached the file, and names
// the files where a header is the cause.
std::optional<ReadingDifference> compare_user_first(const std::string& annotated, const std::string& erased,
                                                    const std::string& user_first, bool cplusplus,
                                                    const std::function<bool(const std::string&)>& own_file);

// The preprocessing tokens of such an output as compare_readings splits it, a `#` line that is no line marker as one; nothing
// when it cannot be split.  For the self-test.
std::optional<std::vector<std::string>> reading_tokens(const std::string& text, bool cplusplus);

struct ReadingsResult
{
    int exit_code {0}; // 0: the same; 2: refused; 3: a tool failure
    std::string err;   // for standard error
};

class TwoReadings
{
public:
    TwoReadings() = default;
    TwoReadings(const TwoReadings&) = delete;
    TwoReadings& operator=(const TwoReadings&) = delete;
    ~TwoReadings();

    // Starts the readings of the program.  `edg` is the command line of the verify run, the source file last; `user_first` is
    // that of the third reading (user_directories_first), empty when the run has no user `-I`; `primary` is the source file as the
    // user named it, `header` the <cerastes.h> of this build.  False (with `why`) when they cannot be started.
    bool start(const std::vector<std::string>& edg, const std::vector<std::string>& user_first,
               const std::string& primary, bool cplusplus, const std::string& header, std::string& why);

    // Waits for all of them and compares the annotated and the erased reading.  What compare_user_first finds is kept for
    // check_user_directories_first, and takes `own_file` (see there).
    ReadingsResult finish(const std::function<bool(const std::string&)>& own_file);

    // After finish() has accepted: the refusal of the third reading (`user_header_passed_by`), rendered; accepts when the run has
    // no third reading.  A third reading that was not compared is a tool failure.
    ReadingsResult check_user_directories_first() const;

    // After finish() has accepted: split_pragma_operator over the annotated reading, its refusal rendered.
    ReadingsResult check_pragma_operators(const std::function<bool(const std::string&)>& system_file) const;

    // After finish() has accepted: evaluation_mode_findings over the annotated reading, its refusals rendered.
    ReadingsResult check_evaluation_modes(const std::function<bool(const std::string&)>& system_file) const;

    // After finish() has accepted: empty_braces_findings over the annotated reading, its refusals rendered (C++ only).
    // `names` is null where the back end did not gather them: a tool failure, for nothing can be judged then.
    ReadingsResult check_empty_braces(const std::function<bool(const std::string&)>& system_file,
                                      const BracedNames* names) const;

    // Both readings again, each also writing the front end's raw listing of every line it reads (`--list`), for the lines
    // that it skips (pragma_gate.h).  `fail_one`: the second run is given a listing it cannot open (a self-test hook).
    bool start_listing(const std::vector<std::string>& edg, const std::string& primary, bool cplusplus,
                       const std::string& header, bool fail_one, std::string& why);

    // Waits for both listing runs and reads their listings.  False (with `why`) when a run fails or ends late.
    bool finish_listing(std::string (&listings)[2], std::string& why);

    // What a reading printed, after finish().  For the self-test.
    std::optional<std::string> output(bool erased) const;

    // Kills what still runs and removes the files.
    void stop();

private:
    struct Child
    {
        pid_t pid {0};
        std::string out;
        std::string err;
        std::string listing; // "" but in a listing run
        int status {0};
    };

    bool spawn(std::string& why);
    bool wait(std::string& why);

    // How many of m_children run: annotated, erased and, with a user `-I`, user-first
    int count() const
    {
        return m_user_first.empty() ? 2 : 3;
    }

    std::vector<std::string> m_edg;
    std::vector<std::string> m_user_first; // empty: no third reading
    std::optional<ReadingsResult> m_third; // what finish() found in it
    std::string m_primary;
    std::string m_header;
    std::string m_dir;
    bool m_cplusplus {false};
    bool m_listing {false};
    bool m_fail_listing {false};
    Child m_children[3];
};

// Record 0076 items 25 and 26: above its last include of a user header the primary file holds only what cannot reach a header, and
// a header ends what it begins.  `facts` is what the back end read of the front end's records, `annotated` the annotated reading,
// `primary` the source file as the user named it, `macro_options` the `-D` options.  Behind every other gate of a run; a run that
// opens no user header passes untouched.
ReadingsResult check_includes_first(const IncludeFacts& facts, const std::optional<std::string>& annotated,
                                    const std::string& primary, const std::vector<std::string>& macro_options,
                                    bool cplusplus);

// Kills the readings that run and removes their files (async-signal-safe; for the driver's signal and crash handlers).
void two_readings_signal_cleanup();

} // namespace cerastes

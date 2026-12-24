// Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// Registers the `cerastes` attribute namespace with the EDG front end
// (decisions 0006 and 0007).  Call register_cerastes_annotations() before
// edg_main().
#pragma once

namespace cerastes {

// Registers the closed namespace `cerastes` and the attributes of its table in
// register_attributes.cpp (the contracts, the proof statements, the ownership and initialization markers, predicate and
// pure).  The table is static, so this may be called more than once.
void register_cerastes_annotations();

// Verify mode only (decision 0017 item 2): puts a recorder in front of EDG's handlers of the diagnostic pragmas
// (pk_diag_suppress/remark/warning/error/once/default and pk_diagnostic), by replacing their entries of EDG's
// `function_pointers` table; each handler then runs unchanged.  Call before edg_main(); the encoder rejects every recorded
// pragma in a verified file (diagnostic_pragma_in_verify).
void install_diag_pragma_recorder();

// Verify mode only (record 0076 item 8, questions 832, 833 and 836): the same recorder in front of EDG's handlers of the
// directives that cerastes accepts none of: `#pragma weak`, `#pragma redefine_extname`, `#pragma pack`, `#ident` and
// `#pragma ident`.  A handler runs for its directive in every position of the unit, also where the front end keeps no IL
// entry of it (a `#pragma weak` in a function body).  Each one in a verified file refuses the program
// (VerifyOutput::refused_pragmas).
void install_refused_pragma_recorders();

} // namespace cerastes

// Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// What the encoder hands to the reader of the front end's attribute events (decision 0011, the amendment "every written
// attribute is accounted for", (a) and (b)).  Defined in encode.cpp.
#pragma once

#include <string>
#include <vector>

#include "edg_il.h"

namespace cerastes {

// (b): an entry of the IL that the encoder's check_attributes visited and accepted.  Only an entry with a place
// (`pos.seq` not 0) stands here: one made from the front end's own text answers for no event.  Entries that the check
// skips (a registered cerastes attribute, an empty attribute, one written in a system file, one without a place) do not.
// The same entry can stand here more than once.
struct AcceptedAttribute
{
    an_attribute_family family;
    std::string namespace_name; // as the IL holds it, "" when none
    std::string name;           // as the IL holds it (`__x__` is not stripped)
    a_source_position pos;      // `seq`, `column`, `orig_seq` and `orig_column`, all four
};

// The entries of this run, in the order the encoder visited them.  Complete after Encoder::run() returned.
const std::vector<AcceptedAttribute>& accepted_attributes();

// (a): the attributes that a verified file may carry besides cerastes's own, by name (`__x__` read as `x`), wherever
// they stand, when written without a namespace or in `gnu` (decision 0011 item 7, record 0014 item 11).
bool allowed_attribute_name(std::string n);

} // namespace cerastes

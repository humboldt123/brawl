#pragma once

#include <types.h>

// The state of a coroutine of a stage operator (see stOperatorUploader::Step and stNewporkSeq in st_newpork.h): m_line is
// the number of the source line to resume at, m_tag is a marker that is stored with it.
// HYPOTHESIS: names; the operators walk through it in processBegin.
struct stOperatorSequence {
    u32 m_tag;
    int m_line;
};

// Each resume point has a marker of its own whose value is 1 (the last one of a coroutine has the value 2). The numbers are
// the original source lines, kept so that the cases can be compared with the binary.
// BYTES: the markers are statics of the file, in the order of their lines. With statics of the function the compiler stores
// the line before the marker, which the original never does.
#define ST_OPERATOR_TAG(lineNumber) static u32 sTag##lineNumber = 1
#define ST_OPERATOR_LAST_TAG(lineNumber) static u32 sTag##lineNumber = 2
#define ST_OPERATOR_SAVE(seq, lineNumber)   \
    do {                                    \
        (seq).m_tag = sTag##lineNumber;     \
        (seq).m_line = (lineNumber);        \
    } while (0)

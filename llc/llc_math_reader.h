#include "llc_reader.h"

#ifndef LLC_MATH_READER_H_261205
#define LLC_MATH_READER_H_261205

nmsp llc
{
    GDEFINE_ENUM_TYPE (MATH_READER_TYPE, s0_t);
    GDEFINE_ENUM_VALUE(MATH_READER_TYPE, LEVEL  , 0);
    GDEFINE_ENUM_VALUE(MATH_READER_TYPE, PAIR   , 1);
    GDEFINE_ENUM_VALUE(MATH_READER_TYPE, LHR    , 2);
    GDEFINE_ENUM_VALUE(MATH_READER_TYPE, RHR    , 3);
    GDEFINE_ENUM_VALUE(MATH_READER_TYPE, TERM   , 4);
    GDEFINE_ENUM_VALUE(MATH_READER_TYPE, UNKNOWN, -1);

    stin err_t mathReaderRulesSet(SReader<MATH_READER_TYPE> & reader) {
        stxp SReaderCommand<MATH_READER_TYPE> openLevel[] =
            {{READER_COMMAND_OPEN_LEVEL, MATH_READER_TYPE_LEVEL, true}};
        stxp SReaderCommand<MATH_READER_TYPE> closeLevel[] =
            {{READER_COMMAND_CLOSE_TERM, MATH_READER_TYPE_TERM, false}, {READER_COMMAND_CLOSE_LEVEL, MATH_READER_TYPE_LEVEL, true}};
        stxp SReaderCommand<MATH_READER_TYPE> openPair[] =
            {{READER_COMMAND_OPEN_PAIR, MATH_READER_TYPE_PAIR, true}};
        stxp SReaderCommand<MATH_READER_TYPE> nextTerm[] =
            {{READER_COMMAND_CLOSE_TERM, MATH_READER_TYPE_TERM, false}, {READER_COMMAND_OPEN_TERM, MATH_READER_TYPE_TERM, false}};
        stxp SReaderCommand<MATH_READER_TYPE> closeTerm[] =
            {{READER_COMMAND_CLOSE_TERM, MATH_READER_TYPE_TERM, false}};
        stxp SReaderRule<MATH_READER_TYPE> rules[] =
            { {{MATH_READER_TYPE_LEVEL}, "(" , openLevel }
            , {{MATH_READER_TYPE_TERM }, ")" , closeLevel}
            , {{MATH_READER_TYPE_TERM }, "=" , openPair  }
            , {{MATH_READER_TYPE_TERM }, "+" , nextTerm  }
            , {{MATH_READER_TYPE_TERM }, "-" , nextTerm  }
            , {{MATH_READER_TYPE_TERM }, "*" , nextTerm  }
            , {{MATH_READER_TYPE_TERM }, "/" , nextTerm  }
            , {{MATH_READER_TYPE_TERM, MATH_READER_TYPE_LEVEL, true}, {}, closeTerm}
            , {{MATH_READER_TYPE_TERM, MATH_READER_TYPE_LHR  , true}, {}, closeTerm}
            , {{MATH_READER_TYPE_TERM, MATH_READER_TYPE_RHR  , true}, {}, closeTerm}
            };
        rtrn readerRulesSet<MATH_READER_TYPE>(reader, rules);
    }
} // nmsp

#endif // LLC_MATH_READER_H_261205

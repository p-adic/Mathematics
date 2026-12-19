// c:/Users/user/Documents/Programming/Utility/BinarySearch/a_Macro.hpp

#pragma once
#include "../../../Utility/Stdstream/a_Macro.hpp"

#ifndef decldecay_t
  #define decldecay_t( VAR ) decay_t<decltype( VAR )>
#endif

#ifndef BS
constexpr bool reactive =
#ifdef REACTIVE
  true;
#else
  false;
#endif
// EXPRESSIONÇ™ANSWERÇÃçLã`íPí≤ä÷êîÇÃéûÅAEXPRESSION >= CONST_TARGETÇÃêÆêîâÇäiî[ÅB
#define BS( ANSWER , MINIMUM , MAXIMUM , EXPRESSION , DESIRED_INEQUALITY , CONST_TARGET , MONOTONICITY , INEQUALITY_FOR_CHECK , UPDATE_U , UPDATE_L , UPDATE_ANSWER , EXTERNAL ) \
  static_assert( ! is_same<decldecay_t( CONST_TARGET ),uint>::value && ! is_same<decldecay_t( CONST_TARGET ),ull>::value ); \
  ll ANSWER = MINIMUM;							\
  {									\
    ll ANSWER ## _L = MINIMUM , ANSWER ## _R = MAXIMUM , ANSWER_LAST;   \
    ANSWER = UPDATE_ANSWER;						\
    bool INIT_BS = true;                                                \
    ll EXPRESSION_BS_LAST , EXPRESSION_BS;                              \
    const ll CONST_TARGET_BS = ( CONST_TARGET );			\
    ll DIFFERENCE_BS;							\
    while( ANSWER ## _L < ANSWER ## _R ){                               \
      DIFFERENCE_BS = ( EXPRESSION_BS = ( EXPRESSION ) ) - CONST_TARGET_BS; \
      assert( INIT_BS || ( ANSWER_LAST < ANSWER ? EXPRESSION_BS_LAST MONOTONICITY EXPRESSION_BS : EXPRESSION_BS MONOTONICITY EXPRESSION_BS_LAST ) ); \
      if( DIFFERENCE_BS INEQUALITY_FOR_CHECK 0 ){			\
        ANSWER ## _R = UPDATE_U;                                        \
      } else {								\
        ANSWER ## _L = UPDATE_L;                                        \
      }									\
      INIT_BS = false;                                                  \
      ANSWER_LAST = ANSWER;                                             \
      EXPRESSION_BS_LAST = EXPRESSION_BS;                               \
      ANSWER = UPDATE_ANSWER;						\
    }									\
    if( ANSWER ## _L > ANSWER ## _R || !( reactive || ( EXPRESSION ) DESIRED_INEQUALITY CONST_TARGET_BS ) ){ \
      ANSWER = EXTERNAL;						\
    }									\
  }									\

// íPí≤ëùâ¡ÇÃéûÇ…EXPRESSION >= CONST_TARGETÇÃç≈è¨âÇäiî[ÅB
#define MIN_GEQ( ANSWER , MINIMUM , MAXIMUM , EXPRESSION , CONST_TARGET ) BS( ANSWER , MINIMUM , MAXIMUM , EXPRESSION , >= , CONST_TARGET , <= , >= , ANSWER , ANSWER + 1 , Mid( ANSWER ## _L , ANSWER ## _R ) , ( MAXIMUM ) + 1 )
// íPí≤ëùâ¡ÇÃéûÇ…EXPRESSION <= CONST_TARGETÇÃç≈ëÂâÇäiî[ÅB
#define MAX_LEQ( ANSWER , MINIMUM , MAXIMUM , EXPRESSION , CONST_TARGET ) BS( ANSWER , MINIMUM , MAXIMUM , EXPRESSION , <= , CONST_TARGET , <= , > , ANSWER - 1 , ANSWER , Mid( ANSWER ## _L + 1 , ANSWER ## _R ) , ( MINIMUM ) - 1 )
// íPí≤å∏è≠ÇÃéûÇ…EXPRESSION >= CONST_TARGETÇÃç≈ëÂâÇäiî[ÅB
#define MAX_GEQ( ANSWER , MINIMUM , MAXIMUM , EXPRESSION , CONST_TARGET ) BS( ANSWER , MINIMUM , MAXIMUM , EXPRESSION , >= , CONST_TARGET , >= , < , ANSWER - 1 , ANSWER , Mid( ANSWER ## _L + 1 , ANSWER ## _R ) , ( MINIMUM ) - 1 )
// íPí≤å∏è≠ÇÃéûÇ…EXPRESSION <= CONST_TARGETÇÃç≈è¨âÇäiî[ÅB
#define MIN_LEQ( ANSWER , MINIMUM , MAXIMUM , EXPRESSION , CONST_TARGET ) BS( ANSWER , MINIMUM , MAXIMUM , EXPRESSION , <= , CONST_TARGET , >= , <= , ANSWER , ANSWER + 1 , Mid( ANSWER ## _L , ANSWER ## _R ) , ( MAXIMUM ) + 1 )
#endif


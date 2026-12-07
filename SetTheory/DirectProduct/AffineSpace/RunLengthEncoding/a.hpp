// c:/Users/user/Documents/Programming/Mathematics/SetTheory/DirectProduct/AffineSpace/RunLengthEncoding/a.hpp

#pragma once
// verify: https://yukicoder.me/submissions/1204885 (Set, IntervalSet, Integral)

#include "../../../../Algebra/Monoid/Group/Module/a.hpp"

// 入力の範囲内で
// (1) GはUのN加群構造である。
// を満たす場合にのみサポート。

// 現区間数をL、代入更新回数をQと置く。

// 構築O(1)

// 一点代入更新O(log L)
// 区間代入更新O(L)
// 区間加算更新O(L)
// 区間作用更新O(L)

// 一点取得O(log L)
// 区間和取得O(L)
// 区間積分取得O(L)

// ただし各成分iをC回参照する間に必ず１回以上iが区間代入更新を行うことが保証されている場合、
// 全操作の合計計算量はO(CQ log Q)で抑えられる。

template <typename MODULE , typename U , typename INT>
class AbstractRunLengthEncoding
{

private:
  MODULE m_G;
  U m_init;
  // m_a[r] = uの時、区間(前の右端,r]にuが格納されている。
  map<INT,U> m_a;

public:
  inline AbstractRunLengthEncoding( MODULE G , const U& init , const INT& dummy );

  inline void Set( const INT& i , const U& u );
  void IntervalSet( const INT& l , const INT& r , const U& u );
  void IntervalAdd( const INT& l , const INT& r , const U& u );
  void IntervalAction( const INT& l , const INT& r , const INT& c );

  // const参照なので更新後に値が変わったり不正になったりすることに注意。
  inline const U& operator[]( const INT& i ) const noexcept;
  inline U Get( const INT& i ) const noexcept;
  inline U IntervalSum( const INT& l , const INT& r );
  // FUNCは自己写像f:U->Uに相当する型。
  // 各i in [l,r]をわたるf(iでの値)の総和を求める。
  template <typename FUNC> U Integral( const INT& l , const INT& r , FUNC f );

};

template <typename U , typename INT>
class RunLengthEncoding :
  public AbstractRunLengthEncoding<Module<INT,U>,U,INT>
{

public:
  inline RunLengthEncoding( const U& init , const INT& dummy );

};

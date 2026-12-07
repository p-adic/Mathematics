// c:/Users/user/Documents/Programming/Mathematics/Algebra/Monoid/Group/Module/DirectSum/a.hpp

#pragma once
#include "../../DirectSum/a.hpp"

// 直和加群G^{\oplus dim}を管理する型。
// pair<int,vector<U>>の要素v = {v0,v1}は
// v0==-1の時v1が空列または長さdimの配列として値を管理し、
// v0!=-1の時はv1が長さ1の配列として標準基底のv0番目のスカラー倍を管理する。
// 和を取るとすぐに長さdimになるので区間加算フェニック木や遅延セグメント木には不向きで、
// 平方分割に向いている。

// m_p_indexにアドレスを格納される変数indexを-1以外に変更すると、
// Product計算時にindex成分のみを計算する。

template <typename R , typename U , typename MODULE>
class DirectSumModule :
  virtual public VirtualRSet<R,pair<int,vector<U>>> ,
  public DirectSumGroup<U,MODULE>
{
 
public:
  inline DirectSumModule( MODULE G , const int& index , const int& dim , const R& dummy );
  pair<int,vector<U>> Action( const R& r , pair<int,vector<U>> v );

};
template <typename R , typename MODULE> DirectSumModule( MODULE , const int& , const int& , const R& ) -> DirectSumModule<R,inner_t<MODULE>,MODULE>;


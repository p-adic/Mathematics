// c:/Users/user/Documents/Programming/Mathematics/Algebra/Monoid/Group/DirectSum/a.hpp

#pragma once
#include "../a.hpp"

// 直和群G^{\oplus dim}を管理する型。
// pair<int,vector<U>>の要素v = {v0,v1}は
// v0==-1の時v1が空列または長さdimの配列として値を管理し、
// v0!=-1の時はv1が長さ1の配列として標準基底のv0番目のスカラー倍を管理する。
// 和を取るとすぐに長さdimになるので累積和やフェニック木やセグメント木には不向きで、
// 平方分割に向いている。

// m_p_indexにアドレスを格納される変数indexを-1以外に変更すると、
// Product計算時にindex成分のみを計算する。

template <typename U , typename GROUP>
class DirectSumGroup :
  virtual public VirtualGroup<pair<int,vector<U>>> ,
  public PointedSet<pair<int,vector<U>>>
{
private:
  GROUP m_G;
  int m_dim;
  // データ構造に渡す際にコピーしてしまうので局所変数にしない。
  const int* m_p_index;
  
public:
  inline DirectSumGroup( GROUP G , const int& index , const int& dim );
  inline pair<int,vector<U>> Transfer( const pair<int,vector<U>>& v );
  pair<int,vector<U>> Product( pair<int,vector<U>> v0 , const pair<int,vector<U>>& v1 );

  inline pair<int,vector<U>> Wrap( const int& index , const U& u ) const noexcept;

};
template <typename GROUP> DirectSumGroup( GROUP , const int& , const int& ) -> DirectSumGroup<inner_t<GROUP>,GROUP>;


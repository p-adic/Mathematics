// c:/Users/user/Documents/Programming/Mathematics/Algebra/Monoid/Group/DirectSum/Dynamic/a.hpp

#pragma once

// 直和群G^{\oplus N}を管理する型。
// 更新クエリ時にmapが膨れ上がるのでフェニック木やセグメント木には不向きで、
// 累積和や平方分割に向いている。

// m_p_indexにアドレスを格納される変数indexを-1以外に変更すると、
// Product計算時にindex成分のみを計算する。

// mapをunordered_mapにするとhack可能になるのでmapを使う。
// 演算の計算量はn個の成分がある場合にO(log n)になるので相当重い。

template <typename U , typename GROUP , typename INT>
class DynamicDirectSumGroup :
  virtual public VirtualGroup<map<INT,U>> ,
  public PointedSet<map<INT,U>>
{
protected:
  GROUP m_G;
  // データ構造に渡す際にコピーしてしまうので局所変数にしない。
  const INT* m_p_index;
  
public:
  inline DynamicDirectSumGroup( GROUP G , const INT& index );
  inline map<INT,U> Transfer( const map<INT,U>& v );
  map<INT,U> Product( map<INT,U> v0 , const map<INT,U>& v1 );

  inline map<INT,U> Wrap( const INT& index , const U& u ) const noexcept;

};
template <typename GROUP , typename INT> DynamicDirectSumGroup( GROUP , const INT& ) -> DynamicDirectSumGroup<inner_t<GROUP>,GROUP>;

// c:/Users/user/Documents/Programming/Mathematics/Algebra/Monoid/Group/Module/DirectSum/Dynamic/a.hpp

#pragma once
#include "../../../DirectSum/Dynamic/a.hpp"

// 直和加群G^{\oplus N}を管理する型。
// 更新クエリ時にmapが膨れ上がるので区間加算フェニック木や遅延セグメント木には不向きで、
// 平方分割に向いている。

// m_p_indexにアドレスを格納される変数indexを-1以外に変更すると、
// Product計算時にindex成分のみを計算する。

// mapをunordered_mapにするとhack可能になるのでmapを使う。
// 演算の計算量はn個の成分がある場合にO(log n)になるので相当重い。

template <typename R , typename U , typename MODULE , typename INT>
class DynamicDirectSumModule :
  virtual public VirtualRSet<R,map<INT,U>> ,
  public DynamicDirectSumGroup<U,MODULE>
{
 
public:
  inline DynamicDirectSumModule( MODULE G , const INT& index , const R& dummy );
  map<INT,U> Action( const R& r , map<INT,U> v );

};
template <typename R , typename MODULE> DynamicDirectSumModule( MODULE , const INT& , const R& ) -> DynamicDirectSumModule<R,inner_t<MODULE>,MODULE>;


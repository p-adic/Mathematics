// c:/Users/user/Documents/Programming/Mathematics/Algebra/Monoid/Group/Module/DirectSum/Dynamic/a_Body.hpp

#pragma once
#include "a.hpp"

#include "../../../DirectSum/Dynamic/a_Body.hpp"

template <typename R , typename U , typename MODULE , typename INT> inline DynamicDirectSumModule<R,U,MODULE>::DynamicDirectSumModule( MODULE G , const INT& index , const R& dummy ) : DynamicDirectSumGroup<U,MODULE>( move( G ) , index ) {}

template <typename R , typename U , typename MODULE , typename INT> map<INT,U> DynamicDirectSumModule<R,U,MODULE>::Action( const R& r , map<INT,U> v ) { for( auto& [i,u] : v ){ u = this->m_G.Action( r , move( u ) ); } return move( v ); }

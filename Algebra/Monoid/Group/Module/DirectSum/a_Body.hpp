// c:/Users/user/Documents/Programming/Mathematics/Algebra/Monoid/Group/Module/DirectSum/a_Body.hpp

#pragma once
#include "a.hpp"

#include "../../DirectSum/a_Body.hpp"

template <typename R , typename U , typename MODULE> inline DirectSumModule<R,U,MODULE>::DirectSumModule( MODULE G , const int& index , const int& dim , const R& dummy ) : DirectSumGroup<U,Group>( move( G ) , index , dim ) {}

template <typename R , typename U , typename MODULE> pair<int,vector<U>> DirectSumModule<R,U,MODULE>::Action( const R& r , pair<int,vector<U>> v ) { for( auto& u : v.second ){ u = this->m_G.Action( r , move( u ) ); } return move( v ); }

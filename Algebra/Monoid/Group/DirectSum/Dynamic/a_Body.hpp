// c:/Users/user/Documents/Programming/Mathematics/Algebra/Monoid/Group/DirectSum/Dynamic/a_Body.hpp

#pragma once
#include "a.hpp"

#include "../a_Body.hpp"

template <typename U , typename GROUP , typename INT> inline DynamicDirectSumGroup<U,GROUP>::DynamicDirectSumGroup( GROUP G , const INT& index ) : PointedSet<map<INT,U>>( map<INT,U>{} ) , m_G( move( G ) ) , m_p_index( &index ) { static_assert( is_same_v<inner_t<GROUP>,U> ); }

template <typename U , typename GROUP , typename INT> inline map<INT,U> DynamicDirectSumGroup<U,GROUP>::Transfer( const map<INT,U>& v ) { map<INT,U> answer = v; for( auto& [i,x] : answer ){ x = m_G.Inverse( x ); } return answer; }

template <typename U , typename GROUP , typename INT>
map<INT,U> DynamicDirectSumGroup<U,GROUP>::Product( map<INT,U> v0 , const map<INT,U>& v1 )
{

  const U& one = m_G.One();
  
  if( *m_p_index == -1 ){

    for( auto& [i,x] : v1 ){

      if( x != one ){
        
        if( v0.count( i ) == 0 ){

          v0[i] = x;

        } else {

          U& y = v0[i];
          y = m_G.Product( move( y ) , x );

        }

      }

    }

  } else {

    if( v1.count( *m_p_index ) > 0 ){

      auto& x = v1.at( *m_p_index );

      if( x != one ){
        
        if( v0.count( *m_p_index ) == 0 ){

          v0[*m_p_index] = x;

        } else {

          U& y = v0[*m_p_index];
          y = m_G.Product( move( y ) , x );

        }

      }

    }
    
  }

  return move( v0 );

}

template <typename U , typename GROUP , typename INT> inline map<INT,U> DynamicDirectSumGroup<U,GROUP>::Wrap( const INT& index , const U& u ) const noexcept { map<INT,U> answer{}; answer[index] = u; return answer; }

// c:/Users/user/Documents/Programming/Mathematics/SetTheory/DirectProduct/AffineSpace/RunLengthEncoding/a_Body.hpp

#pragma once
#include "a.hpp"

#include "../../../../Algebra/Monoid/Group/Module/a_Body.hpp"

template <typename MODULE , typename U , typename INT> inline AbstractRunLengthEncoding<MODULE,U,INT>::AbstractRunLengthEncoding( MODULE G , const U& init , const INT& dummy ) : m_G( move( G ) ) , m_init( init ) , m_a() { static_assert( is_same_v<U,inner_t<MODULE>> ); }
template <typename U , typename INT> inline RunLengthEncoding<U,INT>::RunLengthEncoding( const U& init , const INT& dummy ) : AbstractRunLengthEncoding<Module<INT,U>,U,INT>( Module<INT,U>{} , init , dummy ) {}

template <typename MODULE , typename U , typename INT> inline void AbstractRunLengthEncoding<MODULE,U,INT>::Set( const INT& i , const U& u ) { IntervalSet( i , i , u ); }

template <typename MODULE , typename U , typename INT>
void AbstractRunLengthEncoding<MODULE,U,INT>::IntervalSet( const INT& l , const INT& r , const U& u )
{

  if( l > r ){

    return;

  }

  U v = Get( l - 1 );
  m_a[l-1] = move( v );
  m_a[r] = u;
  auto itr = --m_a.lower_bound( r );

  while( l <= itr->first ){

    itr = --m_a.erase( itr );

  }

  return;

}

template <typename MODULE , typename U , typename INT>
void AbstractRunLengthEncoding<MODULE,U,INT>::IntervalAdd( const INT& l , const INT& r , const U& u )
{

  if( l > r ){

    return;

  }

  U v = Get( l - 1 );
  m_a[l-1] = move( v );
  v = Get( r );
  m_a[r] = move( v );
  auto itr = m_a.upper_bound( r );

  while( l <= ( --itr )->first ){

    itr->second = m_G.Sum( move( itr->second ) , u );

  }

  return;

}

template <typename MODULE , typename U , typename INT>
void AbstractRunLengthEncoding<MODULE,U,INT>::IntervalAction( const INT& l , const INT& r , const INT& c )
{

  if( l > r ){

    return;

  }

  U v = Get( l - 1 );
  m_a[l-1] = move( v );
  v = Get( r );
  m_a[r] = move( v );
  auto itr = m_a.upper_bound( r );

  while( l <= ( --itr )->first ){

    itr->second = m_G.Action( c , move( itr->second ) );

  }

  return;

}


template <typename MODULE , typename U , typename INT> inline const U& AbstractRunLengthEncoding<MODULE,U,INT>::operator[]( const INT& i )  const noexcept { auto itr = m_a.lower_bound( i ); return itr == m_a.end() ? m_init : itr->second; }
template <typename MODULE , typename U , typename INT> inline U AbstractRunLengthEncoding<MODULE,U,INT>::Get( const INT& i )  const noexcept { return ( *this )[i]; }

template <typename MODULE , typename U , typename INT> inline U AbstractRunLengthEncoding<MODULE,U,INT>::IntervalSum( const INT& l , const INT& r )  { return Intergral( l , r , [&]( U u ){ return move( u ); } ); }

template <typename MODULE , typename U , typename INT>
template <typename FUNC> U AbstractRunLengthEncoding<MODULE,U,INT>::Integral( const INT& l , const INT& r , FUNC f )
{

  U answer = m_G.Zero();
  auto itr = m_a.lower_bound( r ) , begin = m_a.begin();

  if( itr == m_a.end() ){

    if( l <= r ){

      answer = m_G.Action( r - l + 1 , f( m_init ) );

    }
    
  } else {

    while( l <= itr->first ){

      auto& [t,u] = *itr;

      if( itr == begin ){
      
        answer = m_G.Sum( move( answer ) , m_G.Action( min( t , r ) - l + 1 , f( u ) ) );
        break;

      } else {

        --itr;
        answer = m_G.Sum( move( answer ) , m_G.Action( min( t , r ) - max( l - 1 , itr->first ) , f( u ) ) );

      }
    
    }

  }

  return answer;

}

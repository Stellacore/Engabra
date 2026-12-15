// 
// MIT License
// 
// Copyright (c) 2026 Stellacore Corporation
// 
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
// 
// The above copyright notice and this permission notice shall be included in
// all copies or substantial portions of the Software.
// 
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.
// 


#ifndef engabra_g3opsPro_INCL_
#define engabra_g3opsPro_INCL_

/*! \file
\brief Binary product operations (e.g. dot, anti, wedge) for all types.

These products are specific operations that involve two blades. I.e. they
have two arguments, each of which is one of (Scalar, Vector, BiVector,
TriVector) grade.

These functions provide efficient implementation of various convenience
products that are commonly encountered in applications. Examples include
the vector-vector dot() and wedge() products, the vector-bivector dot()
and wedge(), and so on.

The standard product names - dot(), anti(), wedge() - are overloaded for
all available GA types (e.g. Vector, ..., ImSpin, ..., DirPlex, etc).

In general the product functions have names begining with the:
\arg dot<ResultType>(A,B) - lowest grade from product (A*B)
\arg anti<ResultType>(A,B) - intermediate grade of product (A*B)
\arg wedge<ResultType>(A,B) - highest grade from product (A*B)

The list below itemizes significant combinations of the conventional dot()
and wedge() products along with the anti() (anti commutative "commutator")
product which, in G3, is only significant for anti(bivA,bivB). For each
of the argument orders below, there is a product function (not listed
here) that accepts the same arguments, but in the reverse order. The
two argument orders return the same grade value but results may differ
in algebraic sign. For example, dot(vecA,bivB) = -dot(bivB,vecA) while
wedge(vecA,bivB) = wedge(bivB,vecA).

The full inventory of potentially significant dot(), anti(), wedge()
product functions (in G3) includes the following. The "N/A(==AB)" notes
indicate product functions that are entirely redundant to the geometric
product itself (e.g. dotVec(bivA,triB)=bivA*triB). In G3, any function
producing a quadvector is assumed a-priori to be identically zero.

\arg dotSca(scaA, scaB), wedgeSca(scaA, scaB) - N/A:(==AB)
\arg dotVec(scaA, vecB), wedgeVec(scaA, vecB) - N/A:(==AB)
\arg dotBiv(scaA, bivB), wedgeBiv(scaA, bivB) - N/A:(==AB)
\arg dotTri(scaA, triB), wedgeTri(scaA, triB) - N/A:(==AB)

\arg dotSca(vecA, vecB), wedgeBiv(vecA, vecB)
\arg dotVec(vecA, bivB), wedgeTri(vecA, bivB)
\arg dotBiv(vecA, triB), [wedgeQuad(vecA, triB) == 0]

\arg dotSca(bivA, bivB), antiBiv(bivA, bivB), [wedgeQuad(bivA, bivB) == 0]
\arg dotVec(bivA, triB), wedgeVec(bivA, triB) - N/A:(==AB)

\arg dotSca(triA, triB), wedgeSca(triA, triB) - N/A:(==AB)

Of these comprehensive possibilities, the following are the useful ones -
that provide non-trivial result values that are different that the simple
geometric (op*()) product

\arg dotSca(vecA, vecB)  { dotSca(vecB, vecA) is same signature }
\arg dotSca(bivA, bivB)  { dotSca(bivB, bivA) is same signature }
\arg dotVec(vecA, bivB) = -dotVec(bivB, vecA)
\arg dotBiv(vecA, triB) =  dotBiv(triB, vecA)

\arg antiBiv(bivA, bivB)  { -antiBiv(bivB, bivA) is same signature }

\arg wedgeBiv(vecA, vecB)  { -wedge(vecB, vecA) is same signature }
\arg wedgeTri(vecA, bivB) =  wedge(bivB, vecA)


Addition convenience functions are provided for returning native C types
\arg dotDub(vecA, vecB) == dotSca(vecA, vecB)[0];
\arg dotDub(bivA, bivB) == dotSca(bivA, bivB)[0];

Example:
\snippet test_g3opsPro.cpp DoxyExample01

*/


#include "g3opsUni.hpp"
#include "g3_private.hpp"
#include "g3type.hpp"


namespace engabra
{

namespace g3
{

	//! \brief Symmetric, classic vector-vector dot (inner) product
	inline
	double
	dotDub
		( Vector const & vecA
		, Vector const & vecB
		)
	{
		return priv::prodComm(vecA.theData, vecB.theData);
	}

	//! \brief Symmetric bivector-bivector scalar product
	inline
	double
	dotDub
		( BiVector const & bivA
		, BiVector const & bivB
		)
	{
		return (-priv::prodComm(bivA.theData, bivB.theData));
	}


	//! \brief Symmetric, classic vector-vector dot (inner) product
	inline
	Scalar
	dotSca
		( Vector const & vecA
		, Vector const & vecB
		)
	{
		return Scalar{ dotDub(vecA, vecB) };
	}

	//! \brief Symmetric bivector-bivector scalar product
	inline
	Scalar
	dotSca
		( BiVector const & bivA
		, BiVector const & bivB
		)
	{
		return Scalar{ dotDub(bivA, bivB) };
	}

	//! \brief Antisymmetric vector-bivector project-and-rotate product
	inline
	Vector
	dotVec
		( Vector const & vecA
		, BiVector const & bivB
		)
	{
		return (-Vector{ priv::prodAnti(vecA.theData, bivB.theData) });
	}

	//! \brief Symmetric dual of vector
	inline
	BiVector
	dotBiv
		( Vector const & vecA
		, TriVector const & triB
		)
	{
		double const & t0 = triB[0];
		return BiVector{ t0*vecA[0], t0*vecA[1], t0*vecA[2] };
	}


	//! \brief Antisymmetric bivector-bivector "commutator" product
	inline
	BiVector
	antiBiv
		( BiVector const & bivA
		, BiVector const & bivB
		)
	{
		return (-BiVector{ priv::prodAnti(bivA.theData, bivB.theData) });
	}


	//! \brief Antisymmetric, classic, vector-vector wedge (outer) product
	inline
	BiVector
	wedgeBiv
		( Vector const & vecA
		, Vector const & vecB
		)
	{
		return BiVector{ priv::prodAnti(vecA.theData, vecB.theData) };
	}

	//! \brief Symmetric vector-bivector exterior, "extrusion", product
	inline
	TriVector
	wedgeTri
		( Vector const & vecA
		, BiVector const & bivB
		)
	{
		return TriVector{ priv::prodComm(vecA.theData, bivB.theData) };
	}

//=====
//===== Reverse order arguments (for argument types that differ)
//=====

	//! \brief Antisymmetric bivector-vector project-and-rotate product
	inline
	Vector
	dotVec
		( BiVector const & bivA
		, Vector const & vecB
		)
	{
		return -dotVec(vecB, bivA);
	}

	//! \brief Symmetric bivector dual of vector
	inline
	BiVector
	dotBiv
		( TriVector const & triA
		, Vector const & vecB
		)
	{
		return dotBiv(vecB, triA);
	}

	//! \brief Symmetric bivector-vector exterior, "extrusion", product
	inline
	TriVector
	wedgeTri
		( BiVector const & bivA
		, Vector const & vecB
		)
	{
		return wedgeTri(vecB, bivA);
	}

} // [g3]

} // [engabra]


#endif // engabra_g3opsPro_INCL_

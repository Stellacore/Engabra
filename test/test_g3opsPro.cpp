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


/*! \file
\brief Unit tests (and example) code for engabra::g3opsPro
*/


#include "g3opsPro.hpp"

#include "checks.hpp" // testing environment common utilities
#include "g3opsMul.hpp"

#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>


namespace
{

namespace test
{
	//! Storage struct for test cases
	struct ProductGotExp
	{
		std::string const theName{};
		engabra::g3::MultiVector const theGot{};
		engabra::g3::MultiVector const theExp{};
		double const theTol{ std::numeric_limits<double>::epsilon() };

		//! Cast arbitrary types into MultiVector for test use
		template <typename TypeGot, typename TypeExp>
		inline
		static
		ProductGotExp
		from
			( std::string const & name
			, TypeGot const & itemGot
			, TypeExp const & itemExp
			)
		{
			return ProductGotExp
				{ name
				, engabra::g3::MultiVector(itemGot)
				, engabra::g3::MultiVector(itemExp)
				};
		}

		//! Compare theGot and theExp - report any errors to oss
		inline
		void
		checkSelf
			( std::ostream & oss
			) const
		{
			tst::checkGotExp(oss, theGot, theExp, theName, theTol);
		}

	}; // ProductGotExp

} // [anon]

	//! Examples for documentation
	std::string
	test0
		()
	{
		std::ostringstream oss;

		// test case utilities
		std::vector<test::ProductGotExp> testGotExps;
		constexpr std::size_t numProdFuncs{ 9u + 3u };
		testGotExps.reserve(numProdFuncs);

		// Define a few arbitrary blades for testing
		engabra::g3::Vector const vecA{  17., -19., -23. };
		engabra::g3::Vector const vecB{ -29.,  31., -37. };
		engabra::g3::BiVector const bivA{  41.,  43., -47. };
		engabra::g3::BiVector const bivB{ -53., -59.,  61. };
		engabra::g3::TriVector const triA{ -67. };
		engabra::g3::TriVector const triB{  73. };

		// [DoxyExample01]

		using namespace engabra;

		// check (optimized) product function (dot(), anti(), wedge())
		// results against expected values computed from general GA products.

		testGotExps.emplace_back
			(test::ProductGotExp::from
				( "g3::dotDub(vecA, vecB)"
				,  dotDub(vecA, vecB)
				,  (vecA * vecB).theSca[0]
				)
			);

		testGotExps.emplace_back
			(test::ProductGotExp::from
				( "g3::dotDub(bivA, bivB)"
				,  g3::dotDub(bivA, bivB)
				,  (bivA * bivB).theSca[0]
				)
			);

		testGotExps.emplace_back
			(test::ProductGotExp::from
				( "g3::dotSca(vecA, vecB)"
				,  g3::dotSca(vecA, vecB)
				,  (vecA * vecB).theSca
				)
			);

		testGotExps.emplace_back
			(test::ProductGotExp::from
				( "g3::dotSca(bivA, bivB)"
				,  g3::dotSca(bivA, bivB)
				,  (bivA * bivB).theSca
				)
			);

		testGotExps.emplace_back
			(test::ProductGotExp::from
				( "g3::dotVec(vecA, bivB)"
				,  g3::dotVec(vecA, bivB)
				,  (vecA * bivB).theVec
				)
			);

		testGotExps.emplace_back
			(test::ProductGotExp::from
				( "g3::dotBiv(vecA, triB)"
				,  g3::dotBiv(vecA, triB)
				,  (vecA * triB)
				)
			);

		testGotExps.emplace_back
			(test::ProductGotExp::from
				( "g3::antiBiv(bivA, bivB)"
				,  g3::antiBiv(bivA, bivB)
				,  (bivA * bivB).theBiv
				)
			);

		testGotExps.emplace_back
			(test::ProductGotExp::from
				( "g3::wedgeBiv(vecA, vecB)"
				,  g3::wedgeBiv(vecA, vecB)
				,  (vecA * vecB).theBiv
				)
			);

		testGotExps.emplace_back
			(test::ProductGotExp::from
				( "g3::wedgeTri(vecA, bivB)"
				,  g3::wedgeTri(vecA, bivB)
				,  (vecA * bivB).theTri
				)
			);

		// Reverse argument order functions (having unique signatures)

		testGotExps.emplace_back
			(test::ProductGotExp::from
				( "g3::dotVec(bivA, vecB)"
				,  g3::dotVec(bivA, vecB)
				,  (bivA * vecB).theVec
				)
			);

		testGotExps.emplace_back
			(test::ProductGotExp::from
				( "g3::dotBiv(triA, vecB)"
				,  g3::dotBiv(triA, vecB)
				,  (triA * vecB)
				)
			);

		testGotExps.emplace_back
			(test::ProductGotExp::from
				( "g3::wedgeTri(bivA, vecB)"
				,  g3::wedgeTri(bivA, vecB)
				,  (bivA * vecB).theTri
				)
			);

		// [DoxyExample01]

		if (! (numProdFuncs == testGotExps.size()))
		{
			oss << "Failure of numProdFuncs test\n";
			oss << "exp: " << numProdFuncs << '\n';
			oss << "got: " << testGotExps.size() << '\n';
		}

		for (test::ProductGotExp const & testGotExp : testGotExps)
		{
			testGotExp.checkSelf(oss);
		}

		return oss.str();;
	}

}

//! Check behavior of opsPro
int
main
	()
{
	int status{ tst::CTest::fail };
	std::stringstream oss;

	oss << test0();

	if (oss.str().empty()) // Only pass if no errors were encountered
	{
		status = tst::CTest::pass;
	}
	else
	{
		// else report error messages
		std::cerr << "### FAILURE in test file: " << __FILE__ << std::endl;
		std::cerr << oss.str();
	}
	return status;
}


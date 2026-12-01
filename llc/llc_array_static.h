#include "llc_cpow.h"
#include "llc_view.h"

#ifndef LLC_ARRAY_STATIC_H_23627
#define LLC_ARRAY_STATIC_H_23627

nmsp llc
{
#pragma pack(push, 1)
	tpl_t_nu2 stct array_static	{
		stxp		u2_c				N 	= 	_nu2;
		tdfTTCnst(_t);
		tydf		array_static<T, N>	TAStatic;
		tydf		view<TCnst>			VCnst;
		tydf		view<T>				V;
		T			Storage	[N]			;

		ndix	oper		view<T>			()								{ rtrn Storage; }
		ndix	oper		view<TCnst>		()						csnx	{ rtrn Storage; }

		tplT2inxp view<T2>	as				()						nxpt	{ rtrn view<T>{Storage, N}.template as<T2>(); }
		tplT2inxp view<T2>	as				()						csnx	{ rtrn view<TCnst>{Storage, N}.template as<T2>(); }

		ndix	TCnst&		oper[]			(u2_t index)			cnst	{ if_true_tef(index >= N, LLC_FMT_GE_U2, index, N); rtrn Storage[index]; }
		ndix	T&			oper[]			(u2_t index)					{ if_true_tef(index >= N, LLC_FMT_GE_U2, index, N); rtrn Storage[index]; }
		LLC_DEFAULT_OPERATOR(TAStatic
			, (this->size() != other.size()) ? false
			: (this->begin() == other.begin()) ? true
			: ::llc::equal(other.begin(), this->begin(), this->size())
			);
		ndix	u2_t		byte_count		()						csnx	{ rtrn N * szof(T);	}
		ndix	u2_t		bit_count		()						csnx	{ rtrn byte_count() * 8U;	}
		ndix	u2_t		size			()						csnx	{ rtrn N; }
		ndix	T*			begin			()						nxpt	{ rtrn Storage;			}
		ndix	T*			end				()						nxpt	{ rtrn Storage + N;	}
		ndix	TCnst*		begin			()						csnx	{ rtrn Storage;			}
		ndix	TCnst*		end				()						csnx	{ rtrn Storage + N;	}

		err_t		slice			(V & out, u2_t offset, u2_t count = (u2_t)-1)				{
			if_true_fef(offset > N, LLC_FMT_GT_U2, offset, N);
			u2_c					newSize			= N - offset;
			if(count != (u2_t)-1)
				if_true_fef(count > newSize, LLC_FMT_GT_U2, count, newSize);
			out						= {&Storage[offset], ::llc::min(newSize, count)};
			rtrn out.size();
		}
		err_t		slice			(VCnst & out, u2_t offset, u2_t count = (u2_t)-1)	cnst	{
			if_true_fef(offset > N, LLC_FMT_GT_U2, offset, N);
			u2_c					newSize			= N - offset;
			if(count != (u2_t)-1)
				if_true_fef(count > newSize, LLC_FMT_GT_U2, count, newSize);
			out						= {&Storage[offset], ::llc::min(newSize, count)};
			rtrn out.size();
		}
	};
#pragma pack(pop)

	tplTN2usng	asttc		= array_static<T, N>;
	tplTN2usng	astatic		= array_static<T, N>;
	tplTN2usng	sarray		= array_static<T, N>;

	tplN2uusng	astvcst_t	= sarray<vcst_t	, N>;	
	tplN2uusng	astvstr_t	= sarray<vstr_t	, N>;	

	tplN2uusng	astuc_t		= sarray<uc_t, N>; tplN2uusng	astuc_c	= cnst astuc_t<N>; 
	tplN2uusng	astsc_t		= sarray<sc_t, N>; tplN2uusng	astsc_c	= cnst astsc_t<N>; 
	tplN2uusng	astu0_t		= sarray<u0_t, N>; tplN2uusng	astu0_c	= cnst astu0_t<N>; 
	tplN2uusng	astu1_t		= sarray<u1_t, N>; tplN2uusng	astu1_c	= cnst astu1_t<N>; 
	tplN2uusng	astu2_t		= sarray<u2_t, N>; tplN2uusng	astu2_c	= cnst astu2_t<N>; 
	tplN2uusng	astu3_t		= sarray<u3_t, N>; tplN2uusng	astu3_c	= cnst astu3_t<N>; 
	tplN2uusng	asts0_t		= sarray<s0_t, N>; tplN2uusng	asts0_c	= cnst asts0_t<N>; 
	tplN2uusng	asts1_t		= sarray<s1_t, N>; tplN2uusng	asts1_c	= cnst asts1_t<N>; 
	tplN2uusng	asts2_t		= sarray<s2_t, N>; tplN2uusng	asts2_c	= cnst asts2_t<N>; 
	tplN2uusng	asts3_t		= sarray<s3_t, N>; tplN2uusng	asts3_c	= cnst asts3_t<N>; 
	tplN2uusng	astf2_t		= sarray<f2_t, N>; tplN2uusng	astf2_c	= cnst astf2_t<N>; 
	tplN2uusng	astf3_t		= sarray<f3_t, N>; tplN2uusng	astf3_c	= cnst astf3_t<N>; 
	tplN2uusng	astb8_t		= sarray<b8_t, N>; tplN2uusng	astb8_c	= cnst astb8_t<N>; 

	tplN2uusng	astvcu0_t 	= sarray<vcu0_t, N>; 
	tplN2uusng	astvcu1_t	= sarray<vcu1_t, N>; 
	tplN2uusng	astvcu2_t	= sarray<vcu2_t, N>; 
	tplN2uusng	astvcu3_t	= sarray<vcu3_t, N>; 
	tplN2uusng	astvcs0_t 	= sarray<vcs0_t, N>; 
	tplN2uusng	astvcs1_t	= sarray<vcs1_t, N>; 
	tplN2uusng	astvcs2_t	= sarray<vcs2_t, N>; 
	tplN2uusng	astvcs3_t	= sarray<vcs3_t, N>; 
	tplN2uusng	astvcf2_t	= sarray<vcf2_t, N>; 
	tplN2uusng	astvcf3_t	= sarray<vcf3_t, N>; 
	tplN2uusng	astvcb8_t	= sarray<vcb8_t, N>; 
	
	tplTN2sinx	u2_t	size		(asttc<T, N> & /*viewToTest*/)								nxpt	{ rtrn u2_t(N);				}
	tplTN2sinx	u2_t	byte_count	(asttc<T, N> & /*viewToTest*/)								nxpt	{ rtrn u2_t(sizeof(T) * N);	}
	tplTN2sinx	err_t	find		(cnst T & element, cnst sarray<T, N> & target, u2_t offset = 0)		{ rtrn find(element, view<cnst T>{target.begin(), target.size()}, offset); }
	tplN2ustin	vstr_t	str			(astsc_t<N> & arg)													{ rtrn arg.Storage; }
	tplN2usinx	vcst_t	str			(astsc_c<N> & arg)											nxpt	{ rtrn arg.Storage; }

	tplt<u2_t N>
	stct static_string :  astsc_t<N> {
		usng	astsc_t<N>		::Storage;
		u2_t					Count			= {};

		inxp					static_string	()							{}
		inxp					static_string	(astsc_c<N> & other)		: astsc_t<N>(other), Count(vcst_t(other.Storage).size()) {}

		ndix	sc_c&			oper[]			(u2_t index)		cnst	{ if_true_tef(index >= N, LLC_FMT_GE_U2, index, N); rtrn Storage[index]; }
		ndix	sc_t&			oper[]			(u2_t index)				{ if_true_tef(index >= N, LLC_FMT_GE_U2, index, N); rtrn Storage[index]; }
		ndix	b8_t			oper==			(vcst_c & other)	csnx	{ rtrn other == Storage; }
		ndix	b8_t			oper!=			(vcst_c & other)	csnx	{ rtrn other != Storage; }
		tplt<u2_t NOther> ndix b8_t oper==		(sc_c (&other)[NOther])	csnx	{ rtrn vcst_t{Storage} == other; }
		tplt<u2_t NOther> ndix b8_t oper!=		(sc_c (&other)[NOther])	csnx	{ rtrn vcst_t{Storage} != other; }
		ndix	static_string&	oper=			(astsc_c<N>& other) {
			Count		= vcst_t{other.Storage}.size();
			astsc_t<N>::oper=(other);
			rtrn *this;
		}

		ndix	oper			vstr_t			()							{ rtrn Storage; }
		ndix	oper			vcst_t			()					csnx	{ rtrn Storage; }
		ndix	oper			sc_c* 			()					csnx	{ rtrn begin(); }

		ndix	u2_t			byte_count		()					csnx	{ rtrn vcst_t{Storage}.byte_count	(); } 
		ndix	u2_t			bit_count		()					csnx	{ rtrn vcst_t{Storage}.bit_count	(); } 
		ndix	u2_t			size			()					csnx	{ rtrn vcst_t{Storage}.size			(); }
		ndix	sc_t*			begin			()					nxpt	{ rtrn vstr_t{Storage}.begin(); }
		ndix	sc_t*			end				()					nxpt	{ rtrn vstr_t{Storage}.end  (); }
		ndix	sc_c*			begin			()					csnx	{ rtrn vcst_t{Storage}.begin(); }
		ndix	sc_c*			end				()					csnx	{ rtrn vcst_t{Storage}.end  (); }
	};
	tplN2uusng			sstring		= static_string<N>;
	tplTN2sinx	u2_t	size		(cnst sstring<N> & viewToTest)	nxpt	{ rtrn viewToTest.size(); }
	tplTN2sinx	u2_t	byte_count	(cnst sstring<N> & viewToTest)	nxpt	{ rtrn viewToTest.size(); }

	stin sstring<64>	str			(f2_t arg)	{ astsc_t< 64> dest = {}; sprintf_s(dest.Storage, "%f", arg); rtrn dest; }
	stin sstring<384>	str			(f3_t arg)	{ astsc_t<384> dest = {}; sprintf_s(dest.Storage, "%f", arg); rtrn dest; }
	stin sstring< 7>	str			(u1_t arg)	{ astsc_t<  7> dest = {}; sprintf_s(dest.Storage, "%u" , arg); rtrn dest; }
	stin sstring<12>	str			(u2_t arg)	{ astsc_t< 12> dest = {}; sprintf_s(dest.Storage, "%" LLC_FMT_U2, arg); rtrn dest; }
	stin sstring<22>	str			(u3_t arg)	{ astsc_t< 22> dest = {}; sprintf_s(dest.Storage, "%" LLC_FMT_U3, arg); rtrn dest; }
	stin sstring< 8>	str			(s1_t arg)	{ astsc_t<  8> dest = {}; sprintf_s(dest.Storage, "%i", arg); rtrn dest; }
	stin sstring<13>	str			(s2_t arg)	{ astsc_t< 13> dest = {}; sprintf_s(dest.Storage, "%" LLC_FMT_S2, arg); rtrn dest; }
	stin sstring<22>	str			(s3_t arg)	{ astsc_t< 22> dest = {}; sprintf_s(dest.Storage, "%" LLC_FMT_S3, arg); rtrn dest; }
	stxp sstring<5 >	str			(u0_t arg) {
		rtrn	(arg >= 100) ?	astsc_t<5>{digit<2>(arg), digit<1>(arg), digit<0>(arg), 0}
			:	(arg >=  10) ?	astsc_t<5>{digit<1>(arg), digit<0>(arg), 0}
			:					astsc_t<5>{digit<0>(arg), 0}
			;
	}
	stxp sstring<5 >	str			(s0_t arg) {
		rtrn	(arg >=    0) ?	str(u0_t(arg))
			:	(arg <= -100) ?	astsc_t<5>{'-', digit<2>((s1_t)-arg), digit<1>((s1_t)-arg), digit<0>((s1_t)-arg)}
			:	(arg <=  -10) ?	astsc_t<5>{'-', digit<1>((s1_t)-arg), digit<0>((s1_t)-arg)}
			:					astsc_t<5>{'-', digit<0>((s1_t)-arg)}
			;
	}
} // nmsp

#define LLC_USING_ASTATIC()					\
	usng	::llc::sarray, ::llc::sstring	\
		,	::llc::asttc					\
		,	::llc::astb8_t, ::llc::astb8_c	\
		,	::llc::astuc_t, ::llc::astuc_c	\
		,	::llc::astsc_t, ::llc::astsc_c	\
		,	::llc::astu0_t, ::llc::astu0_c	\
		,	::llc::astu1_t, ::llc::astu1_c	\
		,	::llc::astu2_t, ::llc::astu2_c	\
		,	::llc::astu3_t, ::llc::astu3_c	\
		,	::llc::asts0_t, ::llc::asts0_c	\
		,	::llc::asts1_t, ::llc::asts1_c	\
		,	::llc::asts2_t, ::llc::asts2_c	\
		,	::llc::asts3_t, ::llc::asts3_c	\
		,	::llc::astf2_t, ::llc::astf2_c	\
		,	::llc::astf3_t, ::llc::astf3_c

#endif // LLC_ARRAY_STATIC_H_23627

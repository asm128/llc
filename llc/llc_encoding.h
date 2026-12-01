#include "llc_array.h"
#include "llc_bit.h"
#include "llc_string.h"
#include "llc_stdstring.h"

#ifndef LLC_ENCODING_H_23627
#define LLC_ENCODING_H_23627

namespace llc
{
	err_t			hexEncode				(vcu0_c & inputBinary, string & out_hexed	);

	err_t			hexDecode				(vcst_t in_hexed, au0_t & outputBinary	);
	err_t			hexDecode				(vcst_t in_hexed, as0_t & outputBinary	);
	stin	err_t	hexEncode				(const vcs0_t & inputBinary, string & out_hexed	)			{ return hexEncode(vcu0_t{(u0_c*)inputBinary.begin(), inputBinary.size()}, out_hexed); }

	// Based on Gary Ardell's code for VB.
	err_t			ardellEncode			(as2_t & cache, vcu0_c & input, u3_t key, bool salt, au0_t & output);
	err_t			ardellDecode			(as2_t & cache, vcu0_c & input, u3_t key, bool salt, au0_t & output);

	stin	err_t	ardellEncode			(vcu0_c & input, u3_t key, bool salt, au0_t & output)			{ as2_t tempCache; return ardellEncode(tempCache, input, key, salt, output); }
	stin	err_t	ardellDecode			(vcu0_c & input, u3_t key, bool salt, au0_t & output)			{ as2_t tempCache; return ardellDecode(tempCache, input, key, salt, output); }
	stin	err_t	ardellEncode			(const vcs0_t & input, u3_t key, bool salt, au0_t & output)		{ as2_t tempCache; return ardellEncode(tempCache, *(vcu0_c*)&input, key, salt, output); }
	stin	err_t	ardellDecode			(vcu0_c & input, u3_t key, bool salt, as0_t & output)			{ as2_t tempCache; return ardellDecode(tempCache, input, key, salt, *(au0_t*)&output); }

	stin	err_t	ardellEncode			(as2_t & cache, const vcs0_t & input, u3_t key, bool salt, au0_t & output)	{ return ardellEncode(cache, *(vcu0_c*)&input, key, salt, output); }
	stin	err_t	ardellDecode			(as2_t & cache, vcu0_c & input, u3_t key, bool salt, as0_t & output)		{ return ardellDecode(cache, input, key, salt, *(au0_t*)&output); }
	err_t			saltDataSalt			(vcu0_c & binary, au0_t & salted);
	err_t			saltDataUnsalt			(vcu0_c & salted, au0_t & binary);

	tplT err_t		rleEncode				(const view<T> & decoded, au0_t & encoded) {
		u2_t				idxLatest				= 0;
		stxp	u2_c		sizeBlock				= szof(T) + 1;
		for(u2_t iIn = 0; iIn < decoded.size(); ++iIn) {
			cnst T 				& current				= decoded[iIn];
			cnst T				& latest				= decoded[idxLatest];
			if(0 == iIn || 0 != memcmp(&current, &latest, szof(T)) || 255 == (u0_t)encoded[encoded.size() - 1]) {
				u2_c				newSize					= encoded.size() + sizeBlock;
				if_fail_fe(encoded.resize(newSize));
				memcpy(&encoded[encoded.size() - sizeBlock], &current, szof(T));
				encoded[encoded.size() - 1]			= 0;
				idxLatest							= iIn;
			}
			else
				++encoded[encoded.size() - 1];
		}
		return 0;
	}

	tplT err_t		rleDecode			(vcu0_c & encoded, apod<T> & decoded) {
		stxp	u2_c		sizeBlock			= szof(T) + 1;
  		for(u2_t iIn = 0; iIn < encoded.size(); iIn += sizeBlock) {
			cnst T 				& current			= *(T*)&encoded[iIn];
			u0_c				count				= encoded[iIn + szof(T)];
			if_fail_fe(decoded.push_back(current));
			for(u2_t iOut = 0; iOut < count; ++iOut)
				if_fail_fe(decoded.push_back(current));
		}
		return 0;
	}

	// Description at http://en.wikipedia.org/wiki/UTF-8
	stxp	err_t		utf8FromCodePoint	(u2_t codePoint, vstr_t & output) {
		u2_t			count							= 0;
		if(codePoint <= 0x7F)
			count									= 1;
		else if(codePoint <= 0x7FF)
			count									= 2;
		else if(codePoint <= 0xFFFF)
			count									= 3;
		else if(codePoint <= 0x10FFFF)
			count									= 4;
		if(0 == count)
			rtrn (output = {output.begin(), count}).size();
		if(output.size() < count)
			rtrn -1;
		cnst bit_field<u2_t, 6, 6, 6, 14>	codePointBits		= codePoint;
		bit_field<u0_t, 6, 2>			continuation		= {};
		continuation.Set<1>(2);
		switch(count) {
		case 1:
			output[0]								= (sc_t)codePoint;
			break;
		case 2:
			output[0]								= (sc_t)bit_field<u0_t, 5, 3>{}.Set<0>((u0_t)codePointBits.Get<1>()).Set<1>(6).Value;
			output[1]								= (sc_t)continuation.Set<0>((u0_t)codePointBits.Get<0>()).Value;
			break;
		case 3:
			output[0]								= (sc_t)bit_field<u0_t, 4, 4>{}.Set<0>((u0_t)codePointBits.Get<2>()).Set<1>(14).Value;
			output[1]								= (sc_t)continuation.Set<0>((u0_t)codePointBits.Get<1>()).Value;
			output[2]								= (sc_t)continuation.Set<0>((u0_t)codePointBits.Get<0>()).Value;
			break;
		default:
			output[0]								= (sc_t)bit_field<u0_t, 3, 5>{}.Set<0>((u0_t)codePointBits.Get<3>()).Set<1>(30).Value;
			output[1]								= (sc_t)continuation.Set<0>((u0_t)codePointBits.Get<2>()).Value;
			output[2]								= (sc_t)continuation.Set<0>((u0_t)codePointBits.Get<1>()).Value;
			output[3]								= (sc_t)continuation.Set<0>((u0_t)codePointBits.Get<0>()).Value;
			break;
		}
		rtrn (output = {output.begin(), count}).size();
	}
	err_t			utf8FromCodePoint	(u2_t codePoint, string & output);
	err_t			digest				(vcu0_c & input, au2_t & digest);
	err_t			digest				(vcu0_c & input, string & digest);
	stin	err_t	digest				(const vcs0_t & input, string & digest) { return ::llc::digest(*(vcu0_c*)&input, digest); }
}

#endif // LLC_ENCODING_H_23627

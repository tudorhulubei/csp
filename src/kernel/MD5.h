// MD5.h -- C++ wrapper arount the MD5 C interface.

// Translation and modification (c) 1995 by Mordechai T. Abzug

// This translation/ modification is provided "as is," without express or
// implied warranty of any kind.

// The translator/ modifier does not claim (1) that MD5 will do what you think
// it does; (2) that this translation/ modification is accurate; or (3) that
// this software is "merchantible."  (Language for this disclaimer partially
// copied from the disclaimer below).

/*
   Based on:

   MD5.H - header file for MD5C.C
   MDDRIVER.C - test driver for MD2, MD4 and MD5

   Copyright (C) 1991-2, RSA Data Security, Inc. Created 1991. All
   rights reserved.

   License to copy and use this software is granted provided that it
   is identified as the "RSA Data Security, Inc. MD5 Message-Digest
   Algorithm" in all material mentioning or referencing this software
   or this function.

   License is also granted to make and use derivative works provided
   that such works are identified as "derived from the RSA Data
   Security, Inc. MD5 Message-Digest Algorithm" in all material
   mentioning or referencing the derived work.

   RSA Data Security, Inc. makes no representations concerning either
   the merchantability of this software or the suitability of this
   software for any particular purpose. It is provided "as is"
   without express or implied warranty of any kind.

   These notices must be retained in any copies of any part of this
   documentation and/or software.
*/

#ifndef _CSP_KERNEL_MD5_H
#define _CSP_KERNEL_MD5_H


//#include <cstdio>
//#include <fstream>


CSP_NAMESPACE_BEGIN(csp);


/**
 * Class implementing MD5 checksums.  Used in various places in the
 * library, like caching, refutation analysis, etc.
 */
/// MD5 checksums.
class MD5
{
  public:
    /// Constructor.
    MD5();

    /// MD5 block update operation.  Continues an MD5 message-digest
    /// operation, processing another message block, and updating the
    /// context.
    bool update(unsigned char* input, unsigned int input_length);

    /// MD5 update for files.  Like above, except that it works on
    /// files (and uses above as a primitive).
    bool update(std::istream& stream);

    /// MD5 update for istreams.  Like update for files; see above.
    bool update(FILE* file);

    /// MD5 update for ifstreams.  Like update for files; see above.
    bool update(std::ifstream& stream);

    /// MD5 finalization.  Ends an MD5 message-digest operation, writing
    /// the the message digest and zeroizing the context.
    bool finalize();

    /// Constructors for special circumstances.
    /// All these constructors finalize the MD5 context.

    /// Digest string, finalize.
    MD5(unsigned char* asciiz);

    /// Digest stream, finalize.
    MD5(std::istream& stream);

    /// Digest stream, close, finalize.
    MD5(std::ifstream& stream);

    /// Digest file, close, finalize.
    MD5(FILE* file);

    /// Methods to acquire finalized result.

    /// Digest as a 16-byte binary array.
    /// Remember to delete[] the result!
    unsigned char* rawDigest();

    /// Digest as a 33-byte ascii-hex string.
    /// Remember to delete[] the result!
    char* hexDigest();

    /**
     * Output operator.
     *
     * @param stream the stream to output the MD5 object to.
     * @param context the object to print.
     * @return stream.
     */
    friend std::ostream& operator<<(std::ostream& stream, MD5 context);

  private:
    /// Assumes integer is 4 words long.
    typedef unsigned int uint4;
    /// Assumes short integer is 2 words long.
    typedef unsigned short int uint2;

    /// Assumes char is 1 word long.
    typedef unsigned char uint1;

    uint4 state[4];

    /// Number of *bits*, mod 2^64.
    uint4 count[2];

    /// Input buffer.
    uint1 buffer[64];
    uint1 digest[16];
    uint1 finalized;

    /// Called by all constructors.
    void init();

    /// Does the real update work.  Note that length is implied to be 64.
    void transform(uint1 buffer[64]);

    static void encode(uint1* dest, uint4* src, uint4 length);
    static void decode(uint4* dest, uint1* src, uint4 length);
    static void memcpy(uint1* dest, uint1* src, uint4 length);
    static void memset(uint1* start, uint1 val, uint4 length);

    static inline uint4 rotate_left(uint4 x, uint4 n);
    static inline uint4 F(uint4 x, uint4 y, uint4 z);
    static inline uint4 G(uint4 x, uint4 y, uint4 z);
    static inline uint4 H(uint4 x, uint4 y, uint4 z);
    static inline uint4 I(uint4 x, uint4 y, uint4 z);
    static inline void FF(
        uint4& a, uint4 b, uint4 c, uint4 d, uint4 x, uint4 s, uint4 ac);
    static inline void GG(
        uint4& a, uint4 b, uint4 c, uint4 d, uint4 x, uint4 s, uint4 ac);
    static inline void HH(
        uint4& a, uint4 b, uint4 c, uint4 d, uint4 x, uint4 s, uint4 ac);
    static inline void II(
        uint4& a, uint4 b, uint4 c, uint4 d, uint4 x, uint4 s, uint4 ac);
};


CSP_NAMESPACE_END(csp);


#endif // _CSP_KERNEL_MD5_H

// Local Variables:
// mode: C++
// End:

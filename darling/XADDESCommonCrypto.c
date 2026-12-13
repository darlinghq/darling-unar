/*
 * Copyright (C) 2026 Lubos Dolezel
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2.1 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Lesser General Public License for more details.
 */

// The DES_set_key/DES_encrypt interface of Crypto/des.h (used by the PackIt parser), on top of the
// public CommonCrypto DES. Crypto/des.c, a third-party DES without a licence statement, is not built.

#include "Crypto/des.h"

#include <CommonCrypto/CommonCryptor.h>
#include <string.h>

// DES_key_schedule is an opaque structure to the callers: the key schedule is left to CommonCrypto
// and the 8 key bytes are kept in the structure.
_Static_assert(sizeof(DES_key_schedule) >= 8, "DES_key_schedule has to hold the key");

void DES_set_key(const uint8_t key[8], DES_key_schedule *ks)
{
	memset(ks, 0, sizeof(*ks));
	memcpy(ks, key, 8);
}

void DES_encrypt(uint8_t block[8], int decrypt, DES_key_schedule *ks)
{
	uint8_t out[8];
	size_t moved = 0;
	CCCryptorStatus status = CCCrypt(decrypt ? kCCDecrypt : kCCEncrypt, kCCAlgorithmDES, kCCOptionECBMode,
		ks, kCCKeySizeDES, NULL, block, 8, out, sizeof(out), &moved);
	if (status == kCCSuccess && moved == 8)
		memcpy(block, out, 8);
}

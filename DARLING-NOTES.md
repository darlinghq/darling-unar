# Darling build notes

`CMakeLists.txt` builds XADMaster as the private framework `XADMaster.framework` and `unar` and `lsar`
as Mac binaries, inside Darling's build (`src/external/unar` there). The source lists are the ones of
XADMaster's own Mac OS X build.

## Licences of what is built

| Part | Licence |
|---|---|
| XADMaster, its handles and parsers, PPMd, WinZipJPEG, RAR code, `CommandLineCommon`, `unar`, `lsar` | LGPL 2.1 or later (MacPaw) |
| `libxad` core and clients | LGPL 2.1 or later |
| `UniversalDetector` | LGPL 2.1 or later (the `universalchardet` sources carry the Mozilla MPL/GPL/LGPL tri-licence) |
| `Crypto/aes*`, `Crypto/brg_endian.h` | Brian Gladman's BSD-style licence |
| `Crypto/md5.*` | public domain (Solar Designer) |
| `Crypto/sha.*`, `Crypto/hmac_sha1.*`, `Crypto/hmac_sha256.*` | BSD 3-clause (Aaron D. Gifford) |
| `lzma/` | public domain (Igor Pavlov) |
| `wavpack/` | BSD (Conifer Software, David Bryant) |
| `XADPMArc1Handle.m` | ISC (Simon Howard) |

All of them are compatible with the GPL 3 of Darling.

## Left out

* `XADMaster/Crypto/des.c`: third-party DES code with no licence statement. `darling/XADDESCommonCrypto.c`
  provides the same `DES_set_key`/`DES_encrypt` interface on CommonCrypto's DES.
* `XADMaster/StuffItXEnglishDictionary.c`: a data table with no licence statement of its own.
  `XADStuffItXEnglishHandle.m` is compiled with `XAD_NO_ENGLISH_DICTIONARY` (a small guard added to that
  file), so StuffIt X entries compressed with the "English" method report "not supported"; all others work.
* Not built because Darling is not the target: the Windows, iOS, GNUstep and ICU/iconv platform files,
  the Xcode tests and the Makefile builds.

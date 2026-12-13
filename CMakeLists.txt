# Copyright (C) 2026 Lubos Dolezel
#
# Darling build of XADMaster (the archive library behind The Unarchiver) and its command-line tools
# unar and lsar, built as Mac binaries.
#
# The source lists follow XADMaster's own (Makefile.common and the XADMaster target of
# XADMaster.xcodeproj, the Mac OS X build: Foundation, CFString based XADString, libxad, the in-tree
# WavPack decoder), minus what is left out for licensing reasons, see DARLING-NOTES.md.
cmake_minimum_required(VERSION 3.13)
project(unar)

add_compile_options(-nostdinc -w)
add_definitions(-D_FILE_OFFSET_BITS=64)

set(xadmaster_objc_sources
	XADMaster/CarrylessRangeCoder.m
	XADMaster/Checksums.m
	XADMaster/CRC.m
	XADMaster/CSBlockStreamHandle.m
	XADMaster/CSByteStreamHandle.m
	XADMaster/CSBzip2Handle.m
	XADMaster/CSFileHandle.m
	XADMaster/CSHandle.m
	XADMaster/CSHexDump.m
	XADMaster/CSInputBuffer.m
	XADMaster/CSMemoryHandle.m
	XADMaster/CSMultiFileHandle.m
	XADMaster/CSMultiHandle.m
	XADMaster/CSSegmentedHandle.m
	XADMaster/CSStreamHandle.m
	XADMaster/CSSubHandle.m
	XADMaster/CSZlibHandle.m
	XADMaster/NSDateXAD.m
	XADMaster/NumberParsing.m
	XADMaster/Progress.m
	XADMaster/StuffItXUtilities.m
	XADMaster/XAD7ZipAESHandle.m
	XADMaster/XAD7ZipBCJ2Handle.m
	XADMaster/XAD7ZipBranchHandles.m
	XADMaster/XAD7ZipParser.m
	XADMaster/XADALZipParser.m
	XADMaster/XADAppleDouble.m
	XADMaster/XADAppleSingleParser.m
	XADMaster/XADArParser.m
	XADMaster/XADArchiveParser.m
	XADMaster/XADArchiveParserDescriptions.m
	XADMaster/XADARCCrunchHandle.m
	XADMaster/XADARCCrushHandle.m
	XADMaster/XADARCDistillHandle.m
	XADMaster/XADARCParser.m
	XADMaster/XADARJFastestHandle.m
	XADMaster/XADARJParser.m
	XADMaster/XADBinHexParser.m
	XADMaster/XADBlockHandle.m
	XADMaster/XADBzip2Parser.m
	XADMaster/XADCABBlockHandle.m
	XADMaster/XADCABBlockReader.m
	XADMaster/XADCABParser.m
	XADMaster/XADCFBFParser.m
	XADMaster/XADChecksumHandle.m
	XADMaster/XADCompactProLZHHandle.m
	XADMaster/XADCompactProParser.m
	XADMaster/XADCompactProRLEHandle.m
	XADMaster/XADCompressHandle.m
	XADMaster/XADCompressParser.m
	XADMaster/XADCpioParser.m
	XADMaster/XADCRCHandle.m
	XADMaster/XADCRCSuffixHandle.m
	XADMaster/XADCrunchHandles.m
	XADMaster/XADCrunchParser.m
	XADMaster/XADDeflateHandle.m
	XADMaster/XADDeltaHandle.m
	XADMaster/XADDiskDoublerADnHandle.m
	XADMaster/XADDiskDoublerDDnHandle.m
	XADMaster/XADDiskDoublerMethod2Handle.m
	XADMaster/XADDiskDoublerParser.m
	XADMaster/XADException.m
	XADMaster/XADFastLZSSHandle.m
	XADMaster/XADGzipParser.m
	XADMaster/XADISO9660Parser.m
	XADMaster/XADLArcHandles.m
	XADMaster/XADLBRParser.m
	XADMaster/XADLibXADIOHandle.m
	XADMaster/XADLibXADParser.m
	XADMaster/XADLZHDynamicHandle.m
	XADMaster/XADLZHOldHandles.m
	XADMaster/XADLZHParser.m
	XADMaster/XADLZHSFXParsers.m
	XADMaster/XADLZHStaticHandle.m
	XADMaster/XADLZMA2Handle.m
	XADMaster/XADLZMAAloneParser.m
	XADMaster/XADLZMAHandle.m
	XADMaster/XADLZSSHandle.m
	XADMaster/XADLZXHandle.m
	XADMaster/XADLZXParser.m
	XADMaster/XADMacArchiveParser.m
	XADMaster/XADMacBinaryParser.m
	XADMaster/XADMD5Handle.m
	XADMaster/XADMSLZXHandle.m
	XADMaster/XADMSZipHandle.m
	XADMaster/XADNDSParser.m
	XADMaster/XADNowCompressHandle.m
	XADMaster/XADNowCompressParser.m
	XADMaster/XADNSAParser.m
	XADMaster/XADNSISBzip2Handle.m
	XADMaster/XADNSISParser.m
	XADMaster/XADPackItParser.m
	XADMaster/XADPaddedBlockHandle.m
	XADMaster/XADPath.m
	XADMaster/XADPDFParser.m
	XADMaster/XADPMArc1Handle.m
	XADMaster/XADPNGWriter.m
	XADMaster/XADPowerPackerParser.m
	XADMaster/XADPPMdHandles.m
	XADMaster/XADPPMdParser.m
	XADMaster/XADPrefixCode.m
	XADMaster/XADQuantumHandle.m
	XADMaster/XADRARAESHandle.m
	XADMaster/XADRAR13CryptHandle.m
	XADMaster/XADRAR15CryptHandle.m
	XADMaster/XADRAR15Handle.m
	XADMaster/XADRAR20CryptHandle.m
	XADMaster/XADRAR20Handle.m
	XADMaster/XADRAR30Handle.m
	XADMaster/XADRAR50Handle.m
	XADMaster/XADRARFilters.m
	XADMaster/XADRARInputHandle.m
	XADMaster/XADRAR5Parser.m
	XADMaster/XADRARParser.m
	XADMaster/XADRARVirtualMachine.m
	XADMaster/XADRC4Handle.m
	XADMaster/XADRegex.m
	XADMaster/XADResourceFork.m
	XADMaster/XADRLE90Handle.m
	XADMaster/XADRPMParser.m
	XADMaster/XADSARParser.m
	XADMaster/XADSHA1Handle.m
	XADMaster/XADSimpleUnarchiver.m
	XADMaster/XADSkipHandle.m
	XADMaster/XADSplitFileParser.m
	XADMaster/XADSqueezeHandle.m
	XADMaster/XADSqueezeParser.m
	XADMaster/XADStacLZSHandle.m
	XADMaster/XADString.m
	XADMaster/XADStuffIt13Handle.m
	XADMaster/XADStuffIt5Parser.m
	XADMaster/XADStuffItArsenicHandle.m
	XADMaster/XADStuffItDESHandle.m
	XADMaster/XADStuffItHuffmanHandle.m
	XADMaster/XADStuffItOldHandles.m
	XADMaster/XADStuffItParser.m
	XADMaster/XADStuffItSplitParser.m
	XADMaster/XADStuffItXBlendHandle.m
	XADMaster/XADStuffItXBlockHandle.m
	XADMaster/XADStuffItXCyanideHandle.m
	XADMaster/XADStuffItXDarkhorseHandle.m
	XADMaster/XADStuffItXEnglishHandle.m
	XADMaster/XADStuffItXIronHandle.m
	XADMaster/XADStuffItXX86Handle.m
	XADMaster/XADStuffItXParser.m
	XADMaster/XADSWFGeometry.m
	XADMaster/XADSWFParser.m
	XADMaster/XADSWFTagParser.m
	XADMaster/XADTarParser.m
	XADMaster/XADTarSparseHandle.m
	XADMaster/XADUnarchiver.m
	XADMaster/XADWARCParser.m
	XADMaster/XADWinZipAESHandle.m
	XADMaster/XADWinZipJPEGHandle.m
	XADMaster/XADWinZipWavPackHandle.m
	XADMaster/XADXARParser.m
	XADMaster/XADXORHandle.m
	XADMaster/XADXORSumHandle.m
	XADMaster/XADXZHandle.m
	XADMaster/XADXZParser.m
	XADMaster/XADZipCryptHandle.m
	XADMaster/XADZipImplodeHandle.m
	XADMaster/XADZipParser.m
	XADMaster/XADZipSFXParsers.m
	XADMaster/XADZipShrinkHandle.m
	XADMaster/XADZooParser.m
	XADMaster/PDF/CCITTHandle.m
	XADMaster/PDF/LZWHandle.m
	XADMaster/PDF/NSDictionaryNumberExtension.m
	XADMaster/PDF/PDFEncryptionHandler.m
	XADMaster/PDF/PDFEncryptionUtils.m
	XADMaster/PDF/PDFParser.m
	XADMaster/PDF/PDFStream.m
	XADMaster/XADArchive.m
	XADMaster/Scanning.m
	XADMaster/XADPlatformMacOSX.m
	XADMaster/XADStringCFString.m
)

set(xadmaster_c_sources
	XADMaster/BWT.c
	XADMaster/LZSS.c
	XADMaster/LZW.c
	XADMaster/RARAudioDecoder.c
	XADMaster/RARBug.c
	XADMaster/RARVirtualMachine.c
	XADMaster/Crypto/aes_modes.c
	XADMaster/Crypto/aescrypt.c
	XADMaster/Crypto/aeskey.c
	XADMaster/Crypto/aestab.c
	XADMaster/Crypto/hmac_sha1.c
	XADMaster/Crypto/hmac_sha256.c
	XADMaster/Crypto/md5.c
	XADMaster/Crypto/pbkdf2_hmac_sha256.c
	XADMaster/Crypto/sha.c
	XADMaster/libxad/all.c
	XADMaster/libxad/clients.c
	XADMaster/libxad/unix/emulation.c
	XADMaster/libxad/unix/init.c
	XADMaster/lzma/LzmaDec.c
	XADMaster/lzma/BraIA64.c
	XADMaster/lzma/Bra86.c
	XADMaster/lzma/Bra.c
	XADMaster/lzma/Lzma2Dec.c
	XADMaster/PPMd/Context.c
	XADMaster/PPMd/RangeCoder.c
	XADMaster/PPMd/SubAllocatorBrimstone.c
	XADMaster/PPMd/SubAllocatorVariantG.c
	XADMaster/PPMd/SubAllocatorVariantH.c
	XADMaster/PPMd/SubAllocatorVariantI.c
	XADMaster/PPMd/VariantG.c
	XADMaster/PPMd/VariantH.c
	XADMaster/PPMd/VariantI.c
	XADMaster/WinZipJPEG/ArithmeticDecoder.c
	XADMaster/WinZipJPEG/Decompressor.c
	XADMaster/WinZipJPEG/JPEG.c
	XADMaster/wavpack/common_utils.c
	XADMaster/wavpack/decorr_utils.c
	XADMaster/wavpack/entropy_utils.c
	XADMaster/wavpack/open_legacy.c
	XADMaster/wavpack/open_utils.c
	XADMaster/wavpack/read_words.c
	XADMaster/wavpack/tags.c
	XADMaster/wavpack/unpack.c
	XADMaster/wavpack/unpack_floats.c
	XADMaster/wavpack/unpack_seek.c
	XADMaster/wavpack/unpack_utils.c
	# Darling-side files, see DARLING-NOTES.md
	darling/XADDESCommonCrypto.c
)

# UniversalDetector (character set detection for file names), linked into the framework as
# upstream's Xcode project does with libUniversalDetector.a
set(universaldetector_sources
	UniversalDetector/UniversalDetector.m
	UniversalDetector/universalchardet/kludge.c
	UniversalDetector/WrappedUniversalDetector.cpp
	UniversalDetector/WrappedUniversalDetector.cpp
	UniversalDetector/universalchardet/CharDistribution.cpp
	UniversalDetector/universalchardet/JpCntx.cpp
	UniversalDetector/universalchardet/LangBulgarianModel.cpp
	UniversalDetector/universalchardet/LangCyrillicModel.cpp
	UniversalDetector/universalchardet/LangGreekModel.cpp
	UniversalDetector/universalchardet/LangHebrewModel.cpp
	UniversalDetector/universalchardet/LangHungarianModel.cpp
	UniversalDetector/universalchardet/LangThaiModel.cpp
	UniversalDetector/universalchardet/nsBig5Prober.cpp
	UniversalDetector/universalchardet/nsCharSetProber.cpp
	UniversalDetector/universalchardet/nsEscCharsetProber.cpp
	UniversalDetector/universalchardet/nsEscSM.cpp
	UniversalDetector/universalchardet/nsEUCJPProber.cpp
	UniversalDetector/universalchardet/nsEUCKRProber.cpp
	UniversalDetector/universalchardet/nsEUCTWProber.cpp
	UniversalDetector/universalchardet/nsGB2312Prober.cpp
	UniversalDetector/universalchardet/nsHebrewProber.cpp
	UniversalDetector/universalchardet/nsLatin1Prober.cpp
	UniversalDetector/universalchardet/nsMBCSGroupProber.cpp
	UniversalDetector/universalchardet/nsMBCSSM.cpp
	UniversalDetector/universalchardet/nsSBCharSetProber.cpp
	UniversalDetector/universalchardet/nsSBCSGroupProber.cpp
	UniversalDetector/universalchardet/nsSJISProber.cpp
	UniversalDetector/universalchardet/nsUniversalDetector.cpp
	UniversalDetector/universalchardet/nsUTF8Prober.cpp
)

set_source_files_properties(${xadmaster_objc_sources} PROPERTIES COMPILE_FLAGS "-std=gnu11 -fno-objc-arc")
set_source_files_properties(${xadmaster_c_sources} PROPERTIES COMPILE_FLAGS "-std=gnu11")
# The English method's dictionary table is not built, see DARLING-NOTES.md
set_source_files_properties(XADMaster/XADStuffItXEnglishHandle.m PROPERTIES COMPILE_DEFINITIONS XAD_NO_ENGLISH_DICTIONARY)
set_source_files_properties(UniversalDetector/UniversalDetector.m PROPERTIES COMPILE_FLAGS "-fno-objc-arc")

include_directories(
	${CMAKE_CURRENT_SOURCE_DIR}/XADMaster
	${CMAKE_CURRENT_SOURCE_DIR}/XADMaster/libxad/include
	${CMAKE_CURRENT_SOURCE_DIR}/XADMaster/libxad/unix
	${CMAKE_CURRENT_SOURCE_DIR}/XADMaster/wavpack
	${CMAKE_CURRENT_SOURCE_DIR}/UniversalDetector
)

# 64-bit slices only: the Apple event calls it makes (Finder comments) exist in no 32-bit slice
set(DARLING_LIB_64BIT_ONLY TRUE)
add_framework(XADMaster
	CURRENT_VERSION
	PRIVATE
	VERSION "A"

	SOURCES
		${xadmaster_objc_sources}
		${xadmaster_c_sources}
		${universaldetector_sources}

	DEPENDENCIES
		system
		objc
		Foundation
		CoreFoundation
		CoreServices
		z
		bz2
		iconv
		cxx
)
unset(DARLING_LIB_64BIT_ONLY)

set(xadmaster_headers_dir ${CMAKE_CURRENT_SOURCE_DIR}/XADMaster)

foreach (tool unar lsar)
	set(sources XADMaster/${tool}.m XADMaster/CSCommandLineParser.m XADMaster/CommandLineCommon.m XADMaster/NSStringPrinting.m)
	if (tool STREQUAL lsar)
		list(APPEND sources XADMaster/CSJSONPrinter.m)
	endif ()
	add_darling_executable(${tool} ${sources})
	set_source_files_properties(${sources} PROPERTIES COMPILE_FLAGS "-std=gnu11 -fno-objc-arc")
	target_link_libraries(${tool} XADMaster Foundation CoreFoundation objc)
	install(TARGETS ${tool} DESTINATION libexec/darling/usr/bin)
endforeach ()

install(FILES XADMaster/Extra/unar.1 XADMaster/Extra/lsar.1 DESTINATION libexec/darling/usr/share/man/man1)

PORTNAME=	hydrasdr
DISTVERSIONPREFIX=	v
DISTVERSION=	1.0.3
CATEGORIES=	comms hamradio

MAINTAINER=	unitrunker@unitrunker.net
COMMENT=	HydraSDR RFONE\'s host library and associated tools
WWW=		https://hydrasdr.com/

LICENSE=	GPLv2
LICENSE_FILE=	${WRKSRC}/hydrasdr-tools/LICENSE.md

USES=		cmake pkgconfig
USE_GITHUB=	yes
GH_PROJECT=	rfone_host
USE_LDCONFIG=	yes

CMAKE_ARGS=	-DLIBUSB_INCLUDE_DIR="/usr/include" \
		-DLIBUSB_LIBRARIES="/usr/lib/libusb.so"
CMAKE_OFF=	INSTALL_UDEV_RULES

OPTIONS_DEFINE_x86_64=	SIMD
OPTIONS_DEFINE_i386=	SIMD
OPTIONS_DEFAULT_x86_64=	SIMD
OPTIONS_DEFAULT_i386=	SIMD

SIMD_CFLAGS=	-DFREEBSD_USE_SIMD -msse -msse2 -mfpmath=sse -mmmx

dfly-patch:
	${REINPLACE_CMD} -e 's|<malloc.h>|<stdlib.h>|' \
		-e 's|memalign(alignment, size)|aligned_alloc(alignment, ((size) + (alignment) - 1) / (alignment) * (alignment))|' \
		${WRKSRC}/libhydrasdr/src/iqconverter_float.c ${WRKSRC}/libhydrasdr/src/iqconverter_int16.c

.include <bsd.port.mk>

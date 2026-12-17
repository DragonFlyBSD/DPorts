PORTNAME=	openboard
DISTVERSIONPREFIX=	v
DISTVERSION=	1.7.7
CATEGORIES=	graphics education

PATCH_SITES=	https://github.com/OpenBoard-org/OpenBoard/commit/
PATCHFILES=	41ba5bdcb2d6d10106eccec579e0e2db93c5e9e5.patch:-p1

MAINTAINER=	larone426@gmail.com
COMMENT=	Open source interactive whiteboard application
WWW=		https://www.openboard.org/

LICENSE=	GPLv3

LIB_DEPENDS=	libavcodec.so:multimedia/ffmpeg \
		libavformat.so:multimedia/ffmpeg \
		libavutil.so:multimedia/ffmpeg \
		libpoppler.so:graphics/poppler \
		libpoppler-cpp.so:graphics/poppler \
		libquazip1-qt6.so:archivers/quazip \
		libswresample.so:multimedia/ffmpeg \
		libswscale.so:multimedia/ffmpeg

USES=		cmake:noninja compiler:c++20-lang desktop-file-utils gl perl5 \
		pkgconfig qt:6 shared-mime-info xorg ssl

USE_GITHUB=	yes
GH_ACCOUNT=	OpenBoard-org
GH_PROJECT=	OpenBoard
USE_GL=		opengl
USE_PERL5=	build
USE_QT=		5compat base declarative multimedia positioning svg tools \
		webchannel webengine
USE_XORG=	x11

CMAKE_ARGS=	-DQT_VERSION=6

post-patch:
	${REINPLACE_CMD} 's|%%LOCALBASE%%|${LOCALBASE}|' \
		${WRKSRC}/cmake/DependencyX11.cmake

dfly-patch:
	cd ${WRKSRC}/src && ${REINPLACE_CMD} -E \
		-e 's/defined\(Q_OS_FREEBSD\)/(defined(Q_OS_FREEBSD) || defined(__DragonFly__))/g' \
		-e 's/^#ifdef Q_OS_FREEBSD/#if defined(Q_OS_FREEBSD) || defined(__DragonFly__)/' \
		-e 's/^#ifndef Q_OS_FREEBSD/#if !defined(Q_OS_FREEBSD) \&\& !defined(__DragonFly__)/' \
		frameworks/UBPlatformUtils_linux.cpp podcast/UBPodcastController.cpp \
		web/UBEmbedController.cpp
	cd ${WRKSRC}/src && ${REINPLACE_CMD} -e 's/"FreeBSD|Linux"/"DragonFly|FreeBSD|Linux"/' \
		frameworks/CMakeLists.txt gui/CMakeLists.txt

.include <bsd.port.mk>

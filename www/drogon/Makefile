PORTNAME=	drogon
DISTVERSIONPREFIX=	v
DISTVERSION=	1.9.11
CATEGORIES=	www

MAINTAINER=	zi@FreeBSD.org
COMMENT=	C++14/17/20-based HTTP web application framework
WWW=		https://github.com/drogonframework/drogon

LICENSE=	MIT
LICENSE_FILE=	${WRKSRC}/LICENSE

LIB_DEPENDS=	libjsoncpp.so:devel/jsoncpp \
		libtrantor.so:net/trantor

USES=		cmake ssl
USE_LDCONFIG=	yes
USE_GITHUB=	yes
GH_ACCOUNT=	drogonframework

CXXFLAGS+=	-Wno-error=unused-variable
CMAKE_ARGS=	-DCMAKE_CXX_COMPILER_ID=Clang
CMAKE_OFF=	BUILD_BROTLI BUILD_EXAMPLES BUILD_ORM \
		BUILD_YAML_CONFIG BUILD_DOC USE_SUBMODULE
CMAKE_ON=	BUILD_SHARED_LIBS

PLIST_SUB=	PORTVERSION=${PORTVERSION}

dfly-patch:
	${REINPLACE_CMD} -e 's/STREQUAL "FreeBSD"$$/& AND NOT $${CMAKE_SYSTEM_NAME} STREQUAL "DragonFly"/' \
		${WRKSRC}/CMakeLists.txt
	${REINPLACE_CMD} -e 's/defined __FreeBSD__/(defined __FreeBSD__ || defined __DragonFly__)/g' \
		-e 's/^#ifdef __FreeBSD__$$/#if defined __FreeBSD__ || defined __DragonFly__/' \
		${WRKSRC}/lib/src/AccessLogger.cc ${WRKSRC}/lib/src/Utilities.cc \
		${WRKSRC}/orm_lib/inc/drogon/orm/SqlBinder.h

.include <bsd.port.mk>

PORTNAME=	boinctui
DISTVERSION=	2.7.2
CATEGORIES=	net
MASTER_SITES=	SF/${PORTNAME}
DISTNAME=	${PORTNAME}_${DISTVERSION}

MAINTAINER=	alven@FreeBSD.org
COMMENT=	Fullscreen text-mode manager for BOINC client
WWW=		https://sourceforge.net/projects/boinctui/

LICENSE=	GPLv3
LICENSE_FILE=	${WRKSRC}/gpl-3.0.txt

LIB_DEPENDS=	libexpat.so:textproc/expat2

USES=		autoreconf gmake localbase ncurses:port

GNU_CONFIGURE=	yes
CONFIGURE_ARGS=	--with-boinc-dir=/var/db/boinc

WRKSRC=		${WRKDIR}/${PORTNAME}-${DISTVERSION}

OPTIONS_DEFAULT=	GNUTLS
OPTIONS_SINGLE=		SSL
OPTIONS_SINGLE_SSL=	GNUTLS OPENSSL

GNUTLS_LIB_DEPENDS=	libgnutls.so:security/gnutls
OPENSSL_USES=		ssl
OPENSSL_CONFIGURE_ON=	--without-gnutls

post-install:
	${STRIP_CMD} ${STAGEDIR}${PREFIX}/bin/${PORTNAME}

dfly-patch:
	${REINPLACE_CMD} -e 's/AC_CHECK_LIB(formw,/AC_CHECK_LIB(form,/' \
		-e 's/AC_CHECK_LIB(panelw,/AC_CHECK_LIB(panel,/' \
		-e 's/AC_CHECK_LIB(menuw,/AC_CHECK_LIB(menu,/' \
		-e 's/locale\.h malloc\.h /locale.h /' \
		${WRKSRC}/configure.in
	${REINPLACE_CMD} -e 's/^#include <malloc\.h>$$/#include <stdlib.h>/' \
		${WRKSRC}/src/tui-main.cpp

.include <bsd.port.mk>

PORTNAME=	olsrd
DISTVERSIONPREFIX=	v
DISTVERSION=	0.9.8
PORTREVISION=	2
CATEGORIES=	net

MAINTAINER=	decke@FreeBSD.org
COMMENT=	OLSR routing daemon
WWW=		https://www.olsr.org/

LICENSE=	BSD3CLAUSE
LICENSE_FILE=	${WRKSRC}/license.txt

USES=		bison gmake
USE_GITHUB=	yes
USE_LDCONFIG=	yes
USE_RC_SUBR=	olsrd

GH_ACCOUNT=	OLSR
MAKE_ARGS=	VERBOSE=1 mandir=${PREFIX}/share/man

ALL_TARGET=	build_all
INSTALL_TARGET=	install_all

OPTIONS_DEFINE=	MULTI_IF
MULTI_IF_DESC=	IPv4 multiple interface support

MULTI_IF_LIB_DEPENDS=	libnet.so:net/libnet
MULTI_IF_MAKE_ARGS=	LIBNET=1

CFLAGS= -fPIC
post-patch:
	@${CP} ${WRKSRC}/src/cfgparser/cfgfile_gen.c \
		${WRKSRC}/src/cfgparser/olsrd_conf.h \
		${WRKSRC}/lib/httpinfo/src/

post-install:
	@${STRIP_CMD} ${STAGEDIR}${PREFIX}/sbin/${PORTNAME}
	@${STRIP_CMD} ${STAGEDIR}${PREFIX}/lib/*.so.*

dfly-patch:
	${REINPLACE_CMD} -e 's@\(freebsd\*\))@\1|dragonfly*)@g'	\
		${WRKSRC}/make/guess_os.sh
	${GREP} -rl __FreeBSD_kernel__ ${WRKSRC}/src ${WRKSRC}/lib | ${XARGS} \
		${REINPLACE_CMD} -e 's/__FreeBSD_kernel__/__DragonFly__/g'
	${REINPLACE_CMD} -e 's/defined __FreeBSD__ || defined __NetBSD__/defined __FreeBSD__ || defined __DragonFly__ || defined __NetBSD__/' \
		${WRKSRC}/src/lock_file.c
	${REINPLACE_CMD} -e 's/^#if defined __FreeBSD__$$/#if defined __FreeBSD__ || defined __DragonFly__/' \
		${WRKSRC}/lib/pgraph/src/olsrd_pgraph.c

.include <bsd.port.mk>

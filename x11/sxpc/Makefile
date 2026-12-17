PORTNAME=	sxpc
PORTVERSION=	1.4
PORTREVISION=	3
CATEGORIES=	x11
MASTER_SITES=	XCONTRIB/utilities
EXTRACT_SUFX=	.shar.Z

MAINTAINER=	ports@FreeBSD.org
COMMENT=	Simple X Protocol Compressor

USES=		imake xorg
USE_XORG=	xorgproto
NO_WRKSUBDIR=	yes
EXTRACT_CMD=		${GZIP_CMD}
EXTRACT_BEFORE_ARGS=	-dc
EXTRACT_AFTER_ARGS=	| ${SH}

PLIST_FILES=	bin/sxpc share/man/man1/${PORTNAME}.1.gz

dfly-patch:
	${REINPLACE_CMD} -E -e 's/defined[ ]*\([ ]*__FreeBSD__[ ]*\)/(defined(__FreeBSD__) || defined(__DragonFly__))/g' \
		${WRKSRC}/sxpc.c

.include <bsd.port.mk>

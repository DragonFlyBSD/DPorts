PORTNAME=	lipsf
PORTVERSION=	2.00
PORTREVISION=	2
CATEGORIES=	japanese print
MASTER_SITES=	http://hp.vector.co.jp/authors/VA012337/soft/lipsf/
DISTNAME=	${PORTNAME}${PORTVERSION:S/.//}

MAINTAINER=	ports@FreeBSD.org
COMMENT=	Text to LIPS filter
WWW=		https://hp.vector.co.jp/authors/VA012337/soft/lipsf/

USES=		ncurses
WRKSRC=		${WRKDIR}/${PORTNAME}-${PORTVERSION:S/.//}

PLIST_FILES=	bin/lipsf bin/pols share/man/ja/man1/lipsf.1.gz share/man/ja/man1/pols.1.gz
PORTDOCS=	HISTORY Install README TECHKNOW

OPTIONS_DEFINE=	DOCS

CFLAGS= -DMAXNAMLEN=255 -DUSETERMINFO
post-install:
	@${MKDIR} ${STAGEDIR}${DOCSDIR}
	${INSTALL_DATA} ${PORTDOCS:S|^|${WRKSRC}/|} ${STAGEDIR}${DOCSDIR}

dfly-patch:
	${REINPLACE_CMD} -E \
		-e 's/^#if([[:space:]]+)defined \(__FreeBSD__\) && !defined \(OSTYPE\)/#if\1(defined (__FreeBSD__) || defined (__DragonFly__)) \&\& !defined (OSTYPE)/' \
		-e 's/^# if([[:space:]]+)__FreeBSD__ < 3/# if\1defined (__FreeBSD__) \&\& __FreeBSD__ < 3/' \
		${WRKSRC}/machine.h

.include <bsd.port.mk>

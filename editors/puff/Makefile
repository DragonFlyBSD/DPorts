PORTNAME=	puff
PORTVERSION=	1.1
CATEGORIES=	editors
MASTER_SITES=	http://devpit.org/puff/ \
		https://github.com/LeifOfWilsonCreek/puff/releases/download/v${DISTVERSION}/

MAINTAINER=	bilbo@hobbiton.org
COMMENT=	Simple and efficient text editor
WWW=		http://devpit.org/puff/ \
		https://github.com/LeifOfWilsonCreek/puff

LICENSE=	BSD0CLAUSE
LICENSE_FILE=	${WRKSRC}/LICENSE

USES=		ncurses
PLIST_FILES=	bin/puff \
		etc/puff.conf.sample

dfly-patch:
	${REINPLACE_CMD} -e 's|-lcurses|${NCURSESLIBS}|' ${WRKSRC}/Makefile

.include <bsd.port.mk>

PORTNAME=	xwave
PORTVERSION=	2.2
PORTREVISION=	3
CATEGORIES=	audio
MASTER_SITES=	LOCAL/arved
DISTNAME=	${PORTNAME}${PORTVERSION:S/./v/}

MAINTAINER=	a0516@marimga.de
COMMENT=	Audio player/recorder/editor for the X Window System

OPTIONS_DEFINE=	DOCS

WRKSRC=		${WRKDIR}/${PORTNAME}2-981109
USES=		imake xorg
USE_XORG=	xaw
MAKE_JOBS_UNSAFE=	yes

DOC_FILES=	README README-XWAVE2 README.v06 INSTALL

do-install:
	${INSTALL_PROGRAM} ${WRKSRC}/src/xwave ${STAGEDIR}${PREFIX}/bin
	${INSTALL_DATA} ${WRKSRC}/src/XWave ${STAGEDIR}${PREFIX}/lib/X11/app-defaults
	@${MKDIR} ${STAGEDIR}${PREFIX}/share/doc/xwave
.for i in ${DOC_FILES}
	${INSTALL_MAN} ${WRKSRC}/${i} ${STAGEDIR}${PREFIX}/share/doc/xwave
.endfor

dfly-patch:
	${REINPLACE_CMD} -E -e 's/defined[ ]*\([ ]*__FreeBSD__[ ]*\)/(defined(__FreeBSD__) || defined(__DragonFly__))/g' \
		-e 's/^#([[:space:]]*)ifdef[[:space:]]+__FreeBSD__/#\1if defined(__FreeBSD__) || defined(__DragonFly__)/' \
		${WRKSRC}/src/aifc.c ${WRKSRC}/src/au.c ${WRKSRC}/src/audio.c \
		${WRKSRC}/src/button.c ${WRKSRC}/src/effects.c ${WRKSRC}/src/graphics.c \
		${WRKSRC}/src/record_dialog.c ${WRKSRC}/src/riff.c \
		${WRKSRC}/src/endian.h ${WRKSRC}/src/types.h

.include <bsd.port.mk>

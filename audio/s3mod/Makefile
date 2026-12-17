PORTNAME=	s3mod
PORTVERSION=	1.09
DISTVERSIONPREFIX=	v
PORTREVISION=	2
CATEGORIES=	audio
MASTER_SITES=	SUNSITE/apps/sound/players

MAINTAINER=	ports@FreeBSD.org
COMMENT=	MOD/S3M player
WWW=		http://dj1.willowmail.com/~jeske/s3mod.html

ALL_TARGET=	freebsd
PLIST_FILES=	bin/s3mod

post-extract:
	@${CP} ${WRKSRC}/DspDrivers/linux_dsp.c ${WRKSRC}/dsp.c

do-install:
	${INSTALL_PROGRAM} ${WRKSRC}/s3mod ${STAGEDIR}${PREFIX}/bin

dfly-patch:
	${GREP} -rl --include='*.[ch]' __FreeBSD__ ${WRKSRC} | ${XARGS} ${REINPLACE_CMD} -E \
		-e 's/defined[ ]*\([ ]*__FreeBSD__[ ]*\)/(defined(__FreeBSD__) || defined(__DragonFly__))/g' \
		-e 's/^#([[:space:]]*)ifdef[[:space:]]+__FreeBSD__/#\1if defined(__FreeBSD__) || defined(__DragonFly__)/'

.include <bsd.port.mk>

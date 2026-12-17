PORTNAME=	asl
PORTVERSION=	1.42.183
PORTREVISION=	1
CATEGORIES=	devel
MASTER_SITES=	http://john.ccac.rwth-aachen.de:8000/ftp/as/source/c_version/
DISTNAME=	${PORTNAME}-${VERSION}

MAINTAINER=	doconnor@gsoft.com.au
COMMENT=	Assembler for a variety of microcontrollers/-processors
WWW=		http://john.ccac.rwth-aachen.de:8000/as/

LICENSE=	GPLv2
LICENSE_FILE=	${WRKSRC}/COPYING

BROKEN_i386=	typedef redefinition with different types ('unsigned long' vs 'unsigned long long')

ONLY_FOR_ARCHS=	amd64 i386

USES=		gmake
MAKE_ARGS+=	INSTROOT=${STAGEDIR}
WRKSRC=		${WRKDIR}/asl-current

VERSION=	current-142-bld183

post-extract:
	${CP} ${FILESDIR}/Makefile.def ${WRKSRC}

dfly-patch:
	${REINPLACE_CMD} -E \
		-e 's/defined[ ]*\([ ]*__FreeBSD__[ ]*\)/(defined(__FreeBSD__) || defined(__DragonFly__))/g' \
		-e 's/defined[ ]+__FreeBSD__/(defined __FreeBSD__ || defined __DragonFly__)/g' \
		-e 's/^#([[:space:]]*)ifdef[[:space:]]+__FreeBSD__/#\1if defined(__FreeBSD__) || defined(__DragonFly__)/' \
		-e 's/^#([[:space:]]*)ifndef[[:space:]]+__FreeBSD__/#\1if !defined(__FreeBSD__) \&\& !defined(__DragonFly__)/' \
		${WRKSRC}/stdinc.h ${WRKSRC}/sysdefs.h

.include <bsd.port.mk>

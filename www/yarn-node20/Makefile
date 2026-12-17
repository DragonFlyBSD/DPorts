USES=		nodejs:20,run

MASTERDIR=	${.CURDIR}/../yarn-node24

dfly-patch:
	@${REINPLACE_CMD} -i '' -e 's%Linux|FreeBSD)%Linux|FreeBSD|DragonFly)%g' \
		${WRKSRC}/bin/yarn

.include "${MASTERDIR}/Makefile"

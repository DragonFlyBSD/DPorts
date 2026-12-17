PORTNAME=	oclgrind
PORTVERSION=	26.03.1
DISTVERSIONPREFIX=	v
PORTREVISION=	0
PORTEPOCH=	1
CATEGORIES=	devel

MAINTAINER=	ports@FreeBSD.org
COMMENT=	SPIR interpreter and virtual OpenCL device simulator
WWW=		https://github.com/jrprice/Oclgrind

LICENSE=	BSD3CLAUSE
LICENSE_FILE=	${WRKSRC}/LICENSE

LLVM_VER=	${LLVM_DEFAULT}
BUILD_DEPENDS=	opencl>=0:devel/opencl \
		llvm-config${LLVM_VER}:devel/llvm${LLVM_VER}
LIB_DEPENDS=	libOpenCL.so:devel/ocl-icd
RUN_DEPENDS=	opencl>=0:devel/opencl \
		llvm${LLVM_VER}>=0:devel/llvm${LLVM_VER}

USES=		cmake
USE_GITHUB=	yes
GH_ACCOUNT=	jrprice
GH_PROJECT=	Oclgrind
USE_LDCONFIG=	yes

CC=		clang${LLVM_VER}
CXX=		clang++${LLVM_VER}
CPP=		clang-cpp${LLVM_VER}
CFLAGS_riscv64=	-mno-relax

CMAKE_ARGS+=	-DLLVM_DIR=${LOCALBASE}/llvm${LLVM_VER}/lib/cmake/llvm/

.if 1
USE_GCC_VERSION=	14
LIB_DEPENDS+=		libc++.so.1:devel/libcxx${LLVM_VER}
CXXFLAGS+=		-nostdinc++ -nostdlib++ -isystem ${LOCALBASE}/llvm${LLVM_VER}/include/c++/v1
LDFLAGS+=		-L${LOCALBASE}/llvm${LLVM_VER}/lib -Wl,-rpath=${LOCALBASE}/llvm${LLVM_VER}/lib -lc++ -lc++abi -lm
.endif

.include <bsd.port.mk>

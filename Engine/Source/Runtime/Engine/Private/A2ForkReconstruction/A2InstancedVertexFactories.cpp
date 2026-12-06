// A2 fork reconstruction (cluster F): A2 instanced vertex factories. See A2InstancedVertexFactories.h for sources.
// Type registration (IMPLEMENT_VERTEX_FACTORY_TYPE) and the shader-parameter classes live in A2VertexFactoryShaderParameters.cpp.

#include "A2InstancedVertexFactories.h"
#include "MaterialShared.h"
#include "GlobalRenderResources.h"
#include "MeshMaterialShader.h"
#include "MaterialDomain.h"
#include "Rendering/ColorVertexBuffer.h"
#include "HAL/IConsoleManager.h"

// Documented deviation: the .ush sources are a best-effort reconstruction, so local compilation of these VFs is opt-in.
// With 0 (default) only the cooked shipping shaders are used (ShouldCompilePermutation returns false locally).
static TAutoConsoleVariable<int32> CVarA2CompileInstancedVertexFactories(
	TEXT("r.A2.CompileInstancedVertexFactories"), 0,
	TEXT("A2 fork reconstruction: 1 = allow compiling the A2 instanced vertex factories from the reconstructed .ush (shipping predicates apply). 0 = cooked shaders only."),
	ECVF_ReadOnly);

static bool A2AllowLocalCompile() { return CVarA2CompileInstancedVertexFactories.GetValueOnAnyThread() != 0; }

// ------------------------------------------------------------------------------------------------------------
// FA2BaseInstancedStaticMeshVertexFactory
// ------------------------------------------------------------------------------------------------------------

// 0x1451f0ae0: Malloc(0x160); FVertexFactory ctor 0x142dd79c0; vtable 0x1483F0D78; +0x130/+0x138/+0x148 = 0; +0x158 = NumVertices.
FA2BaseInstancedStaticMeshVertexFactory::FA2BaseInstancedStaticMeshVertexFactory(ERHIFeatureLevel::Type InFeatureLevel, int32 InNumVertices)
	: FVertexFactory(InFeatureLevel)
	, NumVertices(InNumVertices)
{
}

bool FA2BaseInstancedStaticMeshVertexFactory::ShouldCompilePermutation(const FVertexFactoryShaderPermutationParameters& Parameters)
{
	// 0x1451f1830
	const bool bShipping = (Parameters.MaterialParameters.FeatureLevel >= ERHIFeatureLevel::ES3_1 && Parameters.MaterialParameters.MaterialDomain == MD_Surface)
		|| Parameters.MaterialParameters.bIsSpecialEngineMaterial;
	return bShipping && A2AllowLocalCompile();
}

void FA2BaseInstancedStaticMeshVertexFactory::ModifyCompilationEnvironment(const FVertexFactoryShaderPermutationParameters& Parameters, FShaderCompilerEnvironment& OutEnvironment)
{
	// Editor-only in shipping builds (not present in the binary). Best effort.
	OutEnvironment.SetDefine(TEXT("A2_INSTANCED_STATIC_MESH"), 1);
}

// 0x1451ef9f0 (PSO precache list; strides unknown at precache time).
void FA2BaseInstancedStaticMeshVertexFactory::GetPSOPrecacheVertexFetchElements(EVertexInputStreamType VertexInputStreamType, FVertexDeclarationElementList& Elements)
{
	Elements.Add(FVertexElement(0, 0, VET_Float3, 0, 0, false));
	Elements.Add(FVertexElement(1, 0, VET_PackedNormal, 1, 0, false));
	Elements.Add(FVertexElement(2, 0, VET_PackedNormal, 2, 0, false));
	Elements.Add(FVertexElement(3, 0, VET_Half4, 3, 0, false));
	Elements.Add(FVertexElement(4, 0, VET_Half4, 4, 0, false));
	Elements.Add(FVertexElement(5, 0, VET_Color, 13, 0, false));
	Elements.Add(FVertexElement(6, 0, VET_UInt, 16, 0, true));
}

// 0x1451f16e0
void FA2BaseInstancedStaticMeshVertexFactory::SetData(FRHICommandListBase& RHICmdList, const FStaticMeshDataType& InData)
{
	if (!Data.IsValid())
	{
		Data = MakeUnique<FStaticMeshDataType>();
	}
	*Data = InData;
	UpdateRHI(RHICmdList);
}

// 0x1451eb860
void FA2BaseInstancedStaticMeshVertexFactory::GetVertexElements(FVertexDeclarationElementList& Elements, EVertexInputStreamType InputStreamType)
{
	check(Data.IsValid());
	Elements.Add(AccessStreamComponent(Data->PositionComponent, 0));
	if (InputStreamType == EVertexInputStreamType::PositionOnly)
	{
		AddPrimitiveIdStreamElement(EVertexInputStreamType::PositionOnly, Elements, 16, 0xFF);
		return;
	}
	Elements.Add(AccessStreamComponent(Data->TangentBasisComponents[0], 1));
	Elements.Add(AccessStreamComponent(Data->TangentBasisComponents[1], 2));

	const int32 NumTexCoords = Data->TextureCoordinates.Num();
	if (NumTexCoords > 0)
	{
		for (int32 Index = 0; Index < NumTexCoords; ++Index)
		{
			Elements.Add(AccessStreamComponent(Data->TextureCoordinates[Index], (uint8)(3 + Index)));
		}
		for (int32 Index = NumTexCoords; Index < 4; ++Index)
		{
			Elements.Add(AccessStreamComponent(Data->TextureCoordinates[NumTexCoords - 1], (uint8)(3 + Index)));
		}
	}

	if (Data->ColorComponentsSRV == nullptr)
	{
		Data->ColorComponentsSRV = GNullColorVertexBuffer.VertexBufferSRV;
		Data->ColorIndexMask = 0;
	}
	const FVertexStreamComponent NullColor(&GNullColorVertexBuffer, 0, 0, VET_Color, EVertexStreamUsage::ManualFetch);
	Elements.Add(AccessStreamComponent(Data->ColorComponent.VertexBuffer ? Data->ColorComponent : NullColor, 13));
}

// 0x1451f0760
void FA2BaseInstancedStaticMeshVertexFactory::InitRHI(FRHICommandListBase& RHICmdList)
{
	FVertexDeclarationElementList Elements;
	GetVertexElements(Elements, EVertexInputStreamType::Default);
	InitDeclaration(Elements, EVertexInputStreamType::Default);
}

// 0x1451f12f0
void FA2BaseInstancedStaticMeshVertexFactory::ReleaseRHI()
{
	FVertexFactory::ReleaseRHI();
	InstanceMatrices.SafeRelease();        // +0x130
}

// ------------------------------------------------------------------------------------------------------------
// FA2InstancedSkinningVertexFactoryBase / TA2InstancedSkinningVertexFactory{Zero,Default}
// ------------------------------------------------------------------------------------------------------------

// 0x1451e9810: FVertexFactory ctor; +0x190 = NumVertices; +0x130..+0x168 = 0; +0x180 Data = null.
FA2InstancedSkinningVertexFactoryBase::FA2InstancedSkinningVertexFactoryBase(ERHIFeatureLevel::Type InFeatureLevel, int32 InNumVertices)
	: FVertexFactory(InFeatureLevel)
	, NumVertices(InNumVertices)
{
}

bool FA2InstancedSkinningVertexFactoryBase::ShouldCompilePermutation(const FVertexFactoryShaderPermutationParameters& Parameters)
{
	// 0x1451f1800
	const bool bShipping = (Parameters.MaterialParameters.FeatureLevel >= ERHIFeatureLevel::ES3_1
			&& Parameters.MaterialParameters.bIsUsedWithSkeletalMesh
			&& Parameters.MaterialParameters.MaterialDomain == MD_Surface)
		|| Parameters.MaterialParameters.bIsSpecialEngineMaterial;
	return bShipping && A2AllowLocalCompile();
}

void FA2InstancedSkinningVertexFactoryBase::ModifyCompilationEnvironment(const FVertexFactoryShaderPermutationParameters& Parameters, FShaderCompilerEnvironment& OutEnvironment)
{
	OutEnvironment.SetDefine(TEXT("A2_INSTANCED_SKINNING"), 1);
	OutEnvironment.SetDefine(TEXT("A2_INSTANCED_SKINNING_DEFAULT"), Parameters.VertexFactoryType == &TA2InstancedSkinningVertexFactoryDefault::StaticType ? 1 : 0);
}

// 0x1451ef710 (shared by both variants). Note: lists 8-influence/primitive-id elements that the runtime
// declaration (0x1451eb310) never creates; kept verbatim since it only feeds PSO precaching.
void FA2InstancedSkinningVertexFactoryBase::GetPSOPrecacheVertexFetchElements(EVertexInputStreamType VertexInputStreamType, FVertexDeclarationElementList& Elements)
{
	Elements.Add(FVertexElement(0, 0, VET_Float3, 0, 0, false));
	Elements.Add(FVertexElement(1, 0, VET_PackedNormal, 1, 0, false));
	Elements.Add(FVertexElement(2, 0, VET_PackedNormal, 2, 0, false));
	Elements.Add(FVertexElement(3, 0, VET_UByte4, 3, 0, false));
	Elements.Add(FVertexElement(4, 0, VET_UByte4, 14, 0, false));
	Elements.Add(FVertexElement(5, 0, VET_UByte4N, 4, 0, false));
	Elements.Add(FVertexElement(6, 0, VET_UByte4N, 15, 0, false));
	Elements.Add(FVertexElement(7, 0, VET_Half4, 5, 0, false));
	Elements.Add(FVertexElement(8, 0, VET_Half4, 6, 0, false));
	Elements.Add(FVertexElement(9, 0, VET_Color, 13, 0, false));
	Elements.Add(FVertexElement(10, 0, VET_UInt, 16, 0, true));
}

// 0x1451f1570
void FA2InstancedSkinningVertexFactoryBase::SetData(FRHICommandListBase& RHICmdList, const FA2InstancedSkinningDataType& InData)
{
	if (!Data.IsValid())
	{
		Data = MakeUnique<FA2InstancedSkinningDataType>();
	}
	*Data = InData;
	UpdateRHI(RHICmdList);
}

// 0x1451eb310
void FA2InstancedSkinningVertexFactoryBase::GetVertexElements(FVertexDeclarationElementList& Elements, EVertexInputStreamType InputStreamType)
{
	check(Data.IsValid());
	Elements.Add(AccessStreamComponent(Data->PositionComponent, 0));
	Elements.Add(AccessStreamComponent(Data->BoneIndices, 3));
	Elements.Add(AccessStreamComponent(Data->BoneWeights, 4));
	if (InputStreamType == EVertexInputStreamType::PositionOnly)
	{
		AddPrimitiveIdStreamElement(EVertexInputStreamType::PositionOnly, Elements, 16, 0xFF);
		return;
	}
	Elements.Add(AccessStreamComponent(Data->TangentBasisComponents[0], 1));
	Elements.Add(AccessStreamComponent(Data->TangentBasisComponents[1], 2));

	const int32 NumTexCoords = Data->TextureCoordinates.Num();
	if (NumTexCoords > 0)
	{
		for (int32 Index = 0; Index < NumTexCoords; ++Index)
		{
			Elements.Add(AccessStreamComponent(Data->TextureCoordinates[Index], (uint8)(5 + Index)));
		}
		for (int32 Index = NumTexCoords; Index < 4; ++Index)
		{
			Elements.Add(AccessStreamComponent(Data->TextureCoordinates[NumTexCoords - 1], (uint8)(5 + Index)));
		}
	}

	if (Data->ColorComponentsSRV == nullptr)
	{
		Data->ColorComponentsSRV = GNullColorVertexBuffer.VertexBufferSRV;
		Data->ColorIndexMask = 0;
	}
	const FVertexStreamComponent NullColor(&GNullColorVertexBuffer, 0, 0, VET_Color, EVertexStreamUsage::ManualFetch);
	Elements.Add(AccessStreamComponent(Data->ColorComponent.VertexBuffer ? Data->ColorComponent : NullColor, 13));
}

// 0x1451f0680 / 0x1451f06f0 (identical; call the virtual element builder)
void FA2InstancedSkinningVertexFactoryBase::InitRHI(FRHICommandListBase& RHICmdList)
{
	FVertexDeclarationElementList Elements;
	GetVertexElements(Elements, EVertexInputStreamType::Default);
	InitDeclaration(Elements, EVertexInputStreamType::Default);
}

// 0x1451f12a0
void FA2InstancedSkinningVertexFactoryBase::ReleaseRHI()
{
	FVertexFactory::ReleaseRHI();
	InstanceMatrices.SafeRelease();        // +0x130
	BoneMatrices.SafeRelease();            // +0x140
	BoneMap.SafeRelease();                 // +0x150
	RefBasesInvMatrix.SafeRelease();       // +0x160
}

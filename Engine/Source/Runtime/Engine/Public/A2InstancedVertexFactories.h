// A2 fork reconstruction.
// A2's instanced vertex factories (A2Shaders plugin module in the shipping game, used by A2InstancedRendering's
// UA2InstancedStaticMeshComponent / UA2InstancedSkinningMeshComponent). Reconstructed from A2-Win64-Shipping.exe
// build 22284; addresses below. Type names, flags and shader-parameter names are shipping-exact (cooked mesh shader
// maps are keyed by them). Member offsets in comments are the shipping (non-editor) ones.
//
//   FA2BaseInstancedStaticMeshVertexFactory  type 0x149C4EB20, flags 0x200A, vtable 0x1483F0D78, size 0x160
//   TA2InstancedSkinningVertexFactoryZero    type 0x149C4EC30, flags 0x208A, vtable 0x1483F1D58, size 0x198
//   TA2InstancedSkinningVertexFactoryDefault type 0x149C4EBC0, flags 0x208A, vtable 0x1483F1C98, size 0x198
//
// Shader files: shipping uses /Plugin/A2Shaders/Private/A2Instanced{StaticMesh,Skinning}VertexFactory.ush. Those
// sources are not shipped; the .ush files under /Engine/Private/A2ForkReconstruction/ are a BEST-EFFORT source
// reconstruction (the cooked shaders are the ground truth). Local compilation of these VFs is therefore gated by
// r.A2.CompileInstancedVertexFactories (default 0, documented deviation) on top of the shipping predicates.

#pragma once

#include "CoreMinimal.h"
#include "VertexFactory.h"
#include "Components.h"
#include "RHIResources.h"
#include "GPUSkinVertexFactory.h"   // FVertexBufferAndSRV

/** Shipping 0x1451eb860 / 0x1451ef9f0 etc. Instanced static mesh VF: stock FStaticMeshDataType streams + instance data SRV. */
class ENGINE_API FA2BaseInstancedStaticMeshVertexFactory : public FVertexFactory
{
	DECLARE_VERTEX_FACTORY_TYPE(FA2BaseInstancedStaticMeshVertexFactory);   // class is ENGINE_API-exported
public:
	FA2BaseInstancedStaticMeshVertexFactory(ERHIFeatureLevel::Type InFeatureLevel, int32 InNumVertices = 0);

	/** 0x1451f1830: ((FeatureLevel >= ES3_1 && Domain == Surface) || bIsSpecialEngineMaterial). */
	static bool ShouldCompilePermutation(const FVertexFactoryShaderPermutationParameters& Parameters);
	static void ModifyCompilationEnvironment(const FVertexFactoryShaderPermutationParameters& Parameters, FShaderCompilerEnvironment& OutEnvironment);
	static void GetPSOPrecacheVertexFetchElements(EVertexInputStreamType VertexInputStreamType, FVertexDeclarationElementList& Elements);

	/** 0x1451f16e0: allocates Data on first use, copies InData, (re)initializes the resource. */
	void SetData(FRHICommandListBase& RHICmdList, const FStaticMeshDataType& InData);
	const FStaticMeshDataType* GetData() const { return Data.Get(); }

	// FRenderResource
	virtual void InitRHI(FRHICommandListBase& RHICmdList) override;   // 0x1451f0760
	virtual void ReleaseRHI() override;                               // 0x1451f12f0
	virtual FString GetFriendlyName() const override { return TEXT("FA2BaseInstancedStaticMeshVertexFactory"); }

	// Per-draw state read by FA2InstancedStaticMeshVertexFactoryShaderParameters (0x1451ef4a0).
	// Pooled (FA2MatrixBufferPoolPolicy: BUF_Dynamic|BUF_ShaderResource vertex buffer, SRV PF_A32B32G32R32F, 3 float4 per instance).
	FVertexBufferAndSRV InstanceMatrices;                 // +0x130 buffer, +0x138 SRV -> GInstanceMatrices
	uint32 InstanceBaseOffset = 0;                        // +0x140 -> GInstanceBaseOffset
	float LightingScale = 1.0f;                           // +0x144 -> GLightingScale

protected:
	/** 0x1451eb860 */
	void GetVertexElements(FVertexDeclarationElementList& Elements, EVertexInputStreamType InputStreamType);

	TUniquePtr<FStaticMeshDataType> Data;                 // +0x148
	int32 NumVertices = 0;                                // +0x158 (LODResources.GetNumVertices(), 0x143f1f4e0)
};

/** Stream data of the skinning VF: FStaticMeshDataType + bone influence streams (shipping 0xE8 bytes, 0x1451f1570). */
struct FA2InstancedSkinningDataType : public FStaticMeshDataType
{
	FVertexStreamComponent BoneIndices;                   // +0xC0 -> ATTRIBUTE3
	FVertexStreamComponent BoneWeights;                   // +0xD0 -> ATTRIBUTE4
	uint32 NumBoneInfluences = 0;                         // +0xE0
	uint32 Pad_E4 = 0;
};

/** Shared base of TA2InstancedSkinningVertexFactory{Zero,Default} (base vtable 0x1483F0140, ctor 0x1451e9810). */
class ENGINE_API FA2InstancedSkinningVertexFactoryBase : public FVertexFactory
{
public:
	FA2InstancedSkinningVertexFactoryBase(ERHIFeatureLevel::Type InFeatureLevel, int32 InNumVertices = 0);

	/** 0x1451f1800: ((FeatureLevel >= ES3_1 && bIsUsedWithSkeletalMesh && Domain == Surface) || bIsSpecialEngineMaterial). */
	static bool ShouldCompilePermutation(const FVertexFactoryShaderPermutationParameters& Parameters);
	static void ModifyCompilationEnvironment(const FVertexFactoryShaderPermutationParameters& Parameters, FShaderCompilerEnvironment& OutEnvironment);
	static void GetPSOPrecacheVertexFetchElements(EVertexInputStreamType VertexInputStreamType, FVertexDeclarationElementList& Elements);

	/** 0x1451f1570 */
	void SetData(FRHICommandListBase& RHICmdList, const FA2InstancedSkinningDataType& InData);
	const FA2InstancedSkinningDataType* GetData() const { return Data.Get(); }

	virtual void InitRHI(FRHICommandListBase& RHICmdList) override;   // 0x1451f0680 / 0x1451f06f0
	virtual void ReleaseRHI() override;                               // 0x1451f12a0

	// Per-draw state read by the skinning shader parameters (0x1451ef230 / 0x1451ef300).
	// Assigned per LOD by the render data's render-thread update (0x1451f2e00) from the render data's pooled buffers.
	FVertexBufferAndSRV InstanceMatrices;                 // +0x130/+0x138 -> GInstanceMatrices   (3 float4 / instance, PF_A32B32G32R32F)
	FVertexBufferAndSRV BoneMatrices;                     // +0x140/+0x148 -> GBoneMatrices       (3 float4 / bone,     PF_A32B32G32R32F)
	FVertexBufferAndSRV BoneMap;                          // +0x150/+0x158 -> GBoneMap            (uint16,              PF_R16_UINT, FA2BoneMapPoolPolicy)
	FVertexBufferAndSRV RefBasesInvMatrix;                // +0x160/+0x168 -> GRefBasesInvMatrix  (3 float4 / bone,     PF_A32B32G32R32F)
	uint32 InstanceBaseOffset = 0;                        // +0x170 -> GInstanceBaseOffset
	uint32 NumBones = 0;                                  // +0x174 -> GNumBones
	uint32 BoneMapBaseOffset = 0;                         // +0x178 -> GBoneMapBaseOffset
	float LightingScale = 1.0f;                           // +0x17C -> GLightingScale

protected:
	/** Virtual slot 23 in shipping (0x1451eb310, shared by both variants). */
	virtual void GetVertexElements(FVertexDeclarationElementList& Elements, EVertexInputStreamType InputStreamType);

	TUniquePtr<FA2InstancedSkinningDataType> Data;        // +0x180
	int32 NumVertices = 0;                                // +0x190 (LODRenderData.GetNumVertices(), +0x104)
};

/** "Zero" variant: instance data only (FA2InstancedSkinningStaticVertexFactoryShaderParameters). 0x1451f07d0 uses it for the LAST LOD (no bone skinning). */
class ENGINE_API TA2InstancedSkinningVertexFactoryZero : public FA2InstancedSkinningVertexFactoryBase
{
	DECLARE_VERTEX_FACTORY_TYPE(TA2InstancedSkinningVertexFactoryZero);   // class is ENGINE_API-exported
public:
	using FA2InstancedSkinningVertexFactoryBase::FA2InstancedSkinningVertexFactoryBase;
	virtual FString GetFriendlyName() const override { return TEXT("TA2InstancedSkinningVertexFactoryZero"); }
};

/** "Default" variant: binds instance + bone data (FA2InstancedSkinningVertexFactoryShaderParameters). */
class ENGINE_API TA2InstancedSkinningVertexFactoryDefault : public FA2InstancedSkinningVertexFactoryBase
{
	DECLARE_VERTEX_FACTORY_TYPE(TA2InstancedSkinningVertexFactoryDefault);   // class is ENGINE_API-exported
public:
	using FA2InstancedSkinningVertexFactoryBase::FA2InstancedSkinningVertexFactoryBase;
	virtual FString GetFriendlyName() const override { return TEXT("TA2InstancedSkinningVertexFactoryDefault"); }
};

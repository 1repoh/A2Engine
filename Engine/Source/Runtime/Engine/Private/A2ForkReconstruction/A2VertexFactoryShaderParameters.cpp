// A2 fork reconstruction.
// Frozen (memory-image) layouts of A2's vertex-factory shader parameter types, so that cooked shader maps
// that reference them can be unfrozen. Only the type layouts are registered here; the vertex factories
// themselves (A2Shaders / A2Rendering plugins in the shipping game) are not reconstructed yet.
//
// Source: FTypeLayoutDesc static initializers in A2-Win64-Shipping.exe (build 22284):
//   FA2InstancedStaticMeshVertexFactoryShaderParameters     init 0x1451F1C20  size 0x14
//   FA2InstancedSkinningStaticVertexFactoryShaderParameters init 0x1451F1850  size 0x14
//   FA2InstancedSkinningVertexFactoryShaderParameters       init 0x1451F1AD0 (fields 0x1451F0DE0)  size 0x2C
//   FA2WorldBatchingVertexFactoryShaderParameters           init 0x1451E12F0  size 0x4 (no fields)
// Field names, types, offsets and order are taken from the per-field FFieldLayoutDesc stores; the layout hash
// covers names, so they must not be renamed.

#include "CoreMinimal.h"
#include "VertexFactory.h"
#include "ShaderParameters.h"
#include "LocalVertexFactory.h"
#include "A2InstancedVertexFactories.h"   // A2 fork reconstruction (cluster F)
#include "MeshMaterialShader.h"
#include "MeshDrawShaderBindings.h"

class FA2InstancedStaticMeshVertexFactoryShaderParameters : public FVertexFactoryShaderParameters
{
	DECLARE_TYPE_LAYOUT(FA2InstancedStaticMeshVertexFactoryShaderParameters, NonVirtual);
public:
	LAYOUT_FIELD(FShaderResourceParameter, InstanceMatricesParm);   // +0x04
	LAYOUT_FIELD(FShaderParameter, InstanceBaseOffsetParm);         // +0x08
	LAYOUT_FIELD(FShaderParameter, LightingScaleParm);              // +0x0E

	// A2 fork reconstruction: ConstructParameters 0x1451e90c0 / 0x1451e8f00 bind (SPF_Optional) "GInstanceMatrices", "GInstanceBaseOffset", "GLightingScale".
	void Bind(const FShaderParameterMap& ParameterMap)
	{
		InstanceMatricesParm.Bind(ParameterMap, TEXT("GInstanceMatrices"));
		InstanceBaseOffsetParm.Bind(ParameterMap, TEXT("GInstanceBaseOffset"));
		LightingScaleParm.Bind(ParameterMap, TEXT("GLightingScale"));
	}
	// 0x1451ef4a0 (VF +0x138 SRV, +0x140 uint, +0x144 float)
	void GetElementShaderBindings(const FSceneInterface* Scene, const FSceneView* View, const FMeshMaterialShader* Shader, const EVertexInputStreamType InputStreamType,
		ERHIFeatureLevel::Type FeatureLevel, const FVertexFactory* VertexFactory, const FMeshBatchElement& BatchElement,
		FMeshDrawSingleShaderBindings& ShaderBindings, FVertexInputStreamArray& VertexStreams) const
	{
		const FA2BaseInstancedStaticMeshVertexFactory* VF = static_cast<const FA2BaseInstancedStaticMeshVertexFactory*>(VertexFactory);
		if (InstanceMatricesParm.IsBound() && VF->InstanceMatrices.VertexBufferSRV) { ShaderBindings.Add(InstanceMatricesParm, VF->InstanceMatrices.VertexBufferSRV.GetReference()); }
		if (InstanceBaseOffsetParm.IsBound()) { ShaderBindings.Add(InstanceBaseOffsetParm, VF->InstanceBaseOffset); }
		if (LightingScaleParm.IsBound()) { ShaderBindings.Add(LightingScaleParm, VF->LightingScale); }
	}
};
IMPLEMENT_TYPE_LAYOUT(FA2InstancedStaticMeshVertexFactoryShaderParameters);

class FA2InstancedSkinningStaticVertexFactoryShaderParameters : public FVertexFactoryShaderParameters
{
	DECLARE_TYPE_LAYOUT(FA2InstancedSkinningStaticVertexFactoryShaderParameters, NonVirtual);
public:
	LAYOUT_FIELD(FShaderResourceParameter, InstanceMatricesParm);   // +0x04
	LAYOUT_FIELD(FShaderParameter, InstanceBaseOffsetParm);         // +0x08
	LAYOUT_FIELD(FShaderParameter, LightingScaleParm);              // +0x0E

	// A2 fork reconstruction: ConstructParameters 0x1451e90c0 / 0x1451e8f00 bind (SPF_Optional) "GInstanceMatrices", "GInstanceBaseOffset", "GLightingScale".
	void Bind(const FShaderParameterMap& ParameterMap)
	{
		InstanceMatricesParm.Bind(ParameterMap, TEXT("GInstanceMatrices"));
		InstanceBaseOffsetParm.Bind(ParameterMap, TEXT("GInstanceBaseOffset"));
		LightingScaleParm.Bind(ParameterMap, TEXT("GLightingScale"));
	}
	// 0x1451ef230 (VF +0x138 SRV, +0x170 uint, +0x17C float)
	void GetElementShaderBindings(const FSceneInterface* Scene, const FSceneView* View, const FMeshMaterialShader* Shader, const EVertexInputStreamType InputStreamType,
		ERHIFeatureLevel::Type FeatureLevel, const FVertexFactory* VertexFactory, const FMeshBatchElement& BatchElement,
		FMeshDrawSingleShaderBindings& ShaderBindings, FVertexInputStreamArray& VertexStreams) const
	{
		const FA2InstancedSkinningVertexFactoryBase* VF = static_cast<const FA2InstancedSkinningVertexFactoryBase*>(VertexFactory);
		if (InstanceMatricesParm.IsBound() && VF->InstanceMatrices.VertexBufferSRV) { ShaderBindings.Add(InstanceMatricesParm, VF->InstanceMatrices.VertexBufferSRV.GetReference()); }
		if (InstanceBaseOffsetParm.IsBound()) { ShaderBindings.Add(InstanceBaseOffsetParm, VF->InstanceBaseOffset); }
		if (LightingScaleParm.IsBound()) { ShaderBindings.Add(LightingScaleParm, VF->LightingScale); }
	}
};
IMPLEMENT_TYPE_LAYOUT(FA2InstancedSkinningStaticVertexFactoryShaderParameters);

class FA2InstancedSkinningVertexFactoryShaderParameters : public FVertexFactoryShaderParameters
{
	DECLARE_TYPE_LAYOUT(FA2InstancedSkinningVertexFactoryShaderParameters, NonVirtual);
public:
	LAYOUT_FIELD(FShaderResourceParameter, InstanceMatricesParm);   // +0x04
	LAYOUT_FIELD(FShaderParameter, InstanceBaseOffsetParm);         // +0x08
	LAYOUT_FIELD(FShaderResourceParameter, BoneMatricesParm);       // +0x0E
	LAYOUT_FIELD(FShaderResourceParameter, RefBasesInvMatrixParm);  // +0x12
	LAYOUT_FIELD(FShaderResourceParameter, BoneMapParm);            // +0x16
	LAYOUT_FIELD(FShaderParameter, NumBonesParm);                   // +0x1A
	LAYOUT_FIELD(FShaderParameter, BoneMapBaseOffsetParm);          // +0x20
	LAYOUT_FIELD(FShaderParameter, LightingScaleParm);              // +0x26

	// A2 fork reconstruction: ConstructParameters 0x1451e8fe0 (all SPF_Optional).
	void Bind(const FShaderParameterMap& ParameterMap)
	{
		InstanceMatricesParm.Bind(ParameterMap, TEXT("GInstanceMatrices"));
		InstanceBaseOffsetParm.Bind(ParameterMap, TEXT("GInstanceBaseOffset"));
		BoneMatricesParm.Bind(ParameterMap, TEXT("GBoneMatrices"));
		RefBasesInvMatrixParm.Bind(ParameterMap, TEXT("GRefBasesInvMatrix"));
		BoneMapParm.Bind(ParameterMap, TEXT("GBoneMap"));
		NumBonesParm.Bind(ParameterMap, TEXT("GNumBones"));
		BoneMapBaseOffsetParm.Bind(ParameterMap, TEXT("GBoneMapBaseOffset"));
		LightingScaleParm.Bind(ParameterMap, TEXT("GLightingScale"));
	}
	// 0x1451ef300: VF +0x138/+0x148/+0x168/+0x158 SRVs, +0x170/+0x174/+0x178 uint, +0x17C float (in this order).
	void GetElementShaderBindings(const FSceneInterface* Scene, const FSceneView* View, const FMeshMaterialShader* Shader, const EVertexInputStreamType InputStreamType,
		ERHIFeatureLevel::Type FeatureLevel, const FVertexFactory* VertexFactory, const FMeshBatchElement& BatchElement,
		FMeshDrawSingleShaderBindings& ShaderBindings, FVertexInputStreamArray& VertexStreams) const
	{
		const FA2InstancedSkinningVertexFactoryBase* VF = static_cast<const FA2InstancedSkinningVertexFactoryBase*>(VertexFactory);
		if (InstanceMatricesParm.IsBound() && VF->InstanceMatrices.VertexBufferSRV) { ShaderBindings.Add(InstanceMatricesParm, VF->InstanceMatrices.VertexBufferSRV.GetReference()); }
		if (InstanceBaseOffsetParm.IsBound()) { ShaderBindings.Add(InstanceBaseOffsetParm, VF->InstanceBaseOffset); }
		if (BoneMatricesParm.IsBound() && VF->BoneMatrices.VertexBufferSRV) { ShaderBindings.Add(BoneMatricesParm, VF->BoneMatrices.VertexBufferSRV.GetReference()); }
		if (RefBasesInvMatrixParm.IsBound() && VF->RefBasesInvMatrix.VertexBufferSRV) { ShaderBindings.Add(RefBasesInvMatrixParm, VF->RefBasesInvMatrix.VertexBufferSRV.GetReference()); }
		if (BoneMapParm.IsBound() && VF->BoneMap.VertexBufferSRV) { ShaderBindings.Add(BoneMapParm, VF->BoneMap.VertexBufferSRV.GetReference()); }
		if (NumBonesParm.IsBound()) { ShaderBindings.Add(NumBonesParm, VF->NumBones); }
		if (BoneMapBaseOffsetParm.IsBound()) { ShaderBindings.Add(BoneMapBaseOffsetParm, VF->BoneMapBaseOffset); }
		if (LightingScaleParm.IsBound()) { ShaderBindings.Add(LightingScaleParm, VF->LightingScale); }
	}
};
IMPLEMENT_TYPE_LAYOUT(FA2InstancedSkinningVertexFactoryShaderParameters);

class FA2WorldBatchingVertexFactoryShaderParameters : public FVertexFactoryShaderParameters
{
	DECLARE_TYPE_LAYOUT(FA2WorldBatchingVertexFactoryShaderParameters, NonVirtual);
};
IMPLEMENT_TYPE_LAYOUT(FA2WorldBatchingVertexFactoryShaderParameters);

static_assert(sizeof(FA2InstancedStaticMeshVertexFactoryShaderParameters) == 0x14, "A2 layout size");
static_assert(sizeof(FA2InstancedSkinningStaticVertexFactoryShaderParameters) == 0x14, "A2 layout size");
static_assert(sizeof(FA2InstancedSkinningVertexFactoryShaderParameters) == 0x2C, "A2 layout size");
static_assert(sizeof(FA2WorldBatchingVertexFactoryShaderParameters) == 0x4, "A2 layout size");

// ---------------------------------------------------------------------------------------------------------------
// A2 fork reconstruction: the A2 vertex factory TYPES, registered under their shipping names so that cooked mesh
// shader maps keyed by them can be unfrozen / re-frozen (FMeshMaterialShader::WriteFrozenVertexFactoryParameters
// needs the VF type to find the parameter layout). Constructor calls in the shipping binary:
//   FA2WorldBatchingVertexFactory            0x140EEC960  flags 0x7026  layout getter 0x1451CFE20
//   TA2InstancedSkinningVertexFactoryZero    0x140EED580  flags 0x208A  layout getter 0x1451E93E0
//   TA2InstancedSkinningVertexFactoryDefault 0x140EED5F0  flags 0x208A  layout getter 0x1451E9430
//   FA2BaseInstancedStaticMeshVertexFactory  0x140EED660  flags 0x200A  layout getter 0x1451E9480
// Every getter returns its parameter layout for SF_Vertex and SF_Pixel only (jump tables decoded).
// Not reconstructed: the actual vertex streams / shader bindings (no A2 instanced components are rendered yet), and
// the original shader paths (/Plugin/A2Shaders/..., /Plugins/A2Rendering/...) which point at A2 plugin sources we
// don't have; placeholders under /Engine/Private/A2ForkReconstruction/ are used instead. Never compiled locally.
// ---------------------------------------------------------------------------------------------------------------
#define A2_DECLARE_PRECOMPILED_VF(Name) 	class Name : public FLocalVertexFactory 	{ 		DECLARE_VERTEX_FACTORY_TYPE(Name); 	public: 		Name() : FLocalVertexFactory(ERHIFeatureLevel::SM5, #Name) {} 		static bool ShouldCompilePermutation(const FVertexFactoryShaderPermutationParameters& Parameters) { return false; } 	};

A2_DECLARE_PRECOMPILED_VF(FA2WorldBatchingVertexFactory)
// TA2InstancedSkinningVertexFactoryZero: real class in A2InstancedVertexFactories.h (cluster F)
// TA2InstancedSkinningVertexFactoryDefault: real class in A2InstancedVertexFactories.h (cluster F)
// FA2BaseInstancedStaticMeshVertexFactory: real class in A2InstancedVertexFactories.h (cluster F)

IMPLEMENT_VERTEX_FACTORY_PARAMETER_TYPE(FA2WorldBatchingVertexFactory, SF_Vertex, FA2WorldBatchingVertexFactoryShaderParameters);
IMPLEMENT_VERTEX_FACTORY_PARAMETER_TYPE(FA2WorldBatchingVertexFactory, SF_Pixel, FA2WorldBatchingVertexFactoryShaderParameters);
IMPLEMENT_VERTEX_FACTORY_PARAMETER_TYPE(TA2InstancedSkinningVertexFactoryZero, SF_Vertex, FA2InstancedSkinningStaticVertexFactoryShaderParameters);
IMPLEMENT_VERTEX_FACTORY_PARAMETER_TYPE(TA2InstancedSkinningVertexFactoryZero, SF_Pixel, FA2InstancedSkinningStaticVertexFactoryShaderParameters);
IMPLEMENT_VERTEX_FACTORY_PARAMETER_TYPE(TA2InstancedSkinningVertexFactoryDefault, SF_Vertex, FA2InstancedSkinningVertexFactoryShaderParameters);
IMPLEMENT_VERTEX_FACTORY_PARAMETER_TYPE(TA2InstancedSkinningVertexFactoryDefault, SF_Pixel, FA2InstancedSkinningVertexFactoryShaderParameters);
IMPLEMENT_VERTEX_FACTORY_PARAMETER_TYPE(FA2BaseInstancedStaticMeshVertexFactory, SF_Vertex, FA2InstancedStaticMeshVertexFactoryShaderParameters);
IMPLEMENT_VERTEX_FACTORY_PARAMETER_TYPE(FA2BaseInstancedStaticMeshVertexFactory, SF_Pixel, FA2InstancedStaticMeshVertexFactoryShaderParameters);

IMPLEMENT_VERTEX_FACTORY_TYPE(FA2WorldBatchingVertexFactory, "/Engine/Private/A2ForkReconstruction/A2WorldBatchingVertexFactory.ush", (EVertexFactoryFlags)0x7026u);
IMPLEMENT_VERTEX_FACTORY_TYPE(TA2InstancedSkinningVertexFactoryZero, "/Engine/Private/A2ForkReconstruction/A2InstancedSkinningVertexFactory.ush", (EVertexFactoryFlags)0x208Au);
IMPLEMENT_VERTEX_FACTORY_TYPE(TA2InstancedSkinningVertexFactoryDefault, "/Engine/Private/A2ForkReconstruction/A2InstancedSkinningVertexFactory.ush", (EVertexFactoryFlags)0x208Au);
IMPLEMENT_VERTEX_FACTORY_TYPE(FA2BaseInstancedStaticMeshVertexFactory, "/Engine/Private/A2ForkReconstruction/A2InstancedStaticMeshVertexFactory.ush", (EVertexFactoryFlags)0x200Au);

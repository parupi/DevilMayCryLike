#pragma once
#include "Graphics/Device/DirectXManager.h"
#include "Graphics/Resource/SrvManager.h"
#include <random>
#include <Math/Vector4.h>
#include <Math/Matrix4x4.h>
#include "World3D/Camera/BaseCamera.h"
#include <Math/Vector2.h>
#include "Debugger/GlobalVariables.h"
#include "Graphics/Rendering/PSO/PSOManager.h"
#include "InstanceData.h"
#include "Particle.h"
#include "ParticleUpdateSystem.h"
#include "ParticleRenderSystem.h"
#include "ParticleGroup.h"
#include "ParticleRenderer.h"
#include "ParticleEmitter.h"
#include "MeshShapeSampler.h"
#include "ParticleMath.h"
#include "VFXFile.h"
#include <memory>
#include "Editor/Windows/ParticleEditor.h"

// StructuredBuffer の要素。Particle.VS.hlsl の同名構造体と並び順を合わせること
struct ParticleForGPU {
	Matrix4x4 WVP;
	Matrix4x4 World;
	Vector4 color;
	Vector4 uvOffsetScale; // xy=UVオフセット / zw=UVスケール
	Vector4 misc; // x=粒ごとの乱数 / y=寿命の進み具合
};

// グループ単位の定数(Particle.PS.hlsl と並び順を合わせること)
struct ParticleGroupConstantsGPU {
	float time;
	float noiseDistortion;
	float noiseColorBlend;
	float emissiveIntensity;

	Vector2 noiseTiling;
	Vector2 noiseScroll;

	float noiseErosion;
	float noiseErosionSoftness;
	float softDistance;
	uint32_t flags; // ParticleShaderFlag の組み合わせ

	Vector3 cameraPosition;
	float _pad0;

	float nearFadeStart;
	float nearFadeEnd;
	float farFadeStart;
	float farFadeEnd;

	Vector3 ambientDustColor;
	float ambientVisibility;

	float lightResponse;
	float colorResponse;
	float alphaScale; // グループ全体に掛ける透明度の倍率
	float debugView; // デバッグ表示
};

// Particle.PS.hlsl の kFlag* と合わせること
enum ParticleShaderFlag : uint32_t {
	kParticleFlagNoise = 1u << 0, // ノイズで質感を付ける
	kParticleFlagGrayscale = 1u << 1, // ノイズの色ではなく明るさだけを使う
	kParticleFlagSoft = 1u << 2, // ソフトパーティクル
	kParticleFlagLit = 1u << 3, // 光源に照らされる（埃）
	kParticleFlagCameraFade = 1u << 4, // カメラからの距離で薄くする
};

struct ParticleGroupGPU {
	uint32_t instancingHandle;
	ParticleForGPU* mappedPtr;
	uint32_t srvIndex;
	BufferHandle vertexHandle = kInvalidBufferHandle;
	BufferHandle indexHandle = kInvalidBufferHandle;
	D3D12_VERTEX_BUFFER_VIEW vbv{};
	D3D12_INDEX_BUFFER_VIEW ibv{};
	uint32_t indexCount = 0;
	// グループ単位の定数（ノイズ・ソフトパーティクルの設定）
	BufferHandle constantsHandle = kInvalidBufferHandle;
	ParticleGroupConstantsGPU* constantsPtr = nullptr;
};

struct ParticleRenderState {
	BlendMode blendMode;
	bool isBillboard;
	uint32_t textureIndex;
	uint32_t noiseTextureIndex = 0;
};

class ParticleManager {
private:
	ParticleManager() = default;
	ParticleManager(const ParticleManager&) = delete;
	ParticleManager& operator=(const ParticleManager&) = delete;
public:
	// シングルトンインスタンスの取得
	static ParticleManager& GetInstance();
	// 終了
	void Finalize();
	// 初期化
	void Initialize(DirectXManager* dxManager, PSOManager* psoManager);
	/// <summary>更新処理</summary>
	/// <param name="deltaTime">VFX用のデルタタイムを渡すこと</param>
	void Update(float deltaTime);
	// 描画
	void Draw();
	// パーティクルグループを登録する
	void CreateParticleGroup(const std::string name_, const std::string textureFilePath, PrimitiveType shape = PrimitiveType::Plane);

	/// <summary>
	/// グループのノイズテクスチャを差し替える
	/// </summary>
	void SetParticleGroupNoiseTexture(const std::string& groupName, const std::string& textureFilePath);

	/// <summary>ノイズテクスチャを指定しないグループが使うテクスチャ</summary>
	static constexpr const char* kDefaultNoiseTexture = "FireNoise.jpg";

	/// <summary>
	/// シーンのワールド座標テクスチャを渡す
	/// </summary>
	void SetSceneWorldPositionSrv(D3D12_GPU_DESCRIPTOR_HANDLE srv) { sceneWorldPositionSrv_ = srv; hasSceneWorldPositionSrv_ = true; }
	// エミッターを生成する関数
	void CreateEmitter(const std::string& emitterName, const std::string& dataName = "");
	// 全てのエミッターを削除する関数
	void DeleteAllEmitters();
#ifdef _DEBUG
	// パーティクル用エディタ。描画は Engine/Editor/Windows/ が回すので、ここでは実体を貸すだけ
	ParticleEditor* GetEditor() { return editor_.get(); }
#endif // DEBUG

public: // 構造体

	struct Color {
		float r, g, b;
	};

	struct MaterialData {
		std::string name_;
		float Ns;
		Color Ka; // 環境光色
		Color Kd; // 拡散反射色
		Color Ks; // 鏡面反射光
		float Ni;
		float d;
		uint32_t illum;
		std::string textureFilePath;
		uint32_t textureIndex = 0;
	};

	struct VertexData {
		Vector4 position;
		Vector2 texcoord;
		Vector3 normal;
	};

	struct ModelData {
		std::vector<VertexData> vertices;
		MaterialData material;
	};

	struct Material {
		Vector4 color;
		bool enableLighting;
		float padding[3];
		Matrix4x4 uvTransform;
	};

private:
	// パーティクル用のリソースの生成
	void CreateParticleResource();
	// WVP用のリソースを生成
	void CreateMaterialResource();
	// パーティクルを生成する関数
	Particle MakeNewParticle(const std::string& name_, const Vector3& translate, const Vector3* direction);

	// Emit / EmitFromMesh の共通実装
	void EmitInternal(const std::string& name, const Vector3& position, uint32_t count, const Vector3* direction);

	ParticleParameters LoadParticleParameters(GlobalVariables* global, const std::string& groupName);

	void CreateParticleGPU(const std::string& name, PrimitiveType shape);

	void CreateParticleRenderer(const std::string& name, const std::string& textureFilePath);

	void RegisterEditorParameters(const std::string& name);

	void UploadInstanceData(const std::string& groupName, const std::vector<InstanceData>& instanceList, size_t instanceCount);
public:

	// nameで指定した名前のパーティクルグループにパーティクルを発生させる関数
	void Emit(const std::string name_, const Vector3& position, uint32_t count);

	/// <summary>
	/// 方向を指定してパーティクルを発生させる
	/// </summary>
	void Emit(const std::string& name, const Vector3& position, uint32_t count, const Vector3& direction);

	/// <summary>
	/// 登録済みエミッターをワンショットで再生する
	/// </summary>
	/// <param name="countScale">発生数の倍率</param>
	/// <returns>登録されていれば true</returns>
	bool PlayVFX(const std::string& emitterName, const Vector3& position, float countScale = 1.0f);
	bool PlayVFX(const std::string& emitterName, const Vector3& position, const Vector3& direction, float countScale = 1.0f);
	/// <summary>
	/// 大きさの倍率つきで再生する
	/// </summary>
	bool PlayVFX(const std::string& emitterName, const Vector3& position, const Vector3& direction, float countScale, float sizeScale);
private:
	// 大きさの倍率
	float emitSizeScale_ = 1.0f;
public:

	// モデルのメッシュ表面からパーティクルを発生させる関数
	void EmitFromMesh(const std::string& groupName, const std::string& modelName, const Matrix4x4& worldMatrix, uint32_t count);

private:
	// 1グループあたりの最大インスタンス数
	const uint32_t kNumMaxInstance = 2048;
	// パーティクル用リソースの宣言
	uint32_t instancingHandle_ = 0;
	uint32_t materialHandle_ = 0;
	uint32_t vertexHandle_ = 0;

	Microsoft::WRL::ComPtr<ID3D12Resource> vertexResource;
	D3D12_VERTEX_BUFFER_VIEW vertexBufferView_{};

	ParticleForGPU* instancingData_ = nullptr;
	Material* materialData_;
	VertexData* vertexData_ = nullptr;
private:
	DirectXManager* dxManager_ = nullptr;
	SrvManager* srvManager_ = nullptr;
	PSOManager* psoManager_ = nullptr;
	BaseCamera* camera_ = nullptr;

	// 更新用のシステム
	ParticleUpdateSystem updateSystem_;
	// 描画設定用のシステム
	ParticleRenderSystem renderSystem_;
	// 最終的な描画クラス
	ParticleRenderer particleRenderer_;

#ifdef _DEBUG
	// エディター用のクラス
	std::unique_ptr<ParticleEditor> editor_;
#endif

	// グローバルバリアース
	GlobalVariables* global_ = &GlobalVariables::GetInstance();

	// ランダム用変数宣言
	std::mt19937 randomEngine;

	// ノイズのスクロールに使う経過時間[s]（VFX時間）。桁落ちしないよう一定時間で畳む
	float shaderTime_ = 0.0f;
	// ソフトパーティクル用のシーンのワールド座標テクスチャ
	D3D12_GPU_DESCRIPTOR_HANDLE sceneWorldPositionSrv_{};
	bool hasSceneWorldPositionSrv_ = false;
	// 描画順に並べたグループ名（毎フレーム並べ直す。使い回して確保を減らす）
	std::vector<std::pair<int, const std::string*>> drawOrder_;
	// グループ単位の定数を書き込む
	void WriteGroupConstants(const ParticleGroup& group, ParticleGroupGPU& gpu);

	// モデル名→メッシュ表面サンプラーのキャッシュ（初回要求時に構築、有効なものだけ保持）
	MeshShapeSampler* GetMeshSampler(const std::string& modelName);

	std::unordered_map<std::string, ParticleGroup> particleGroups_;
	// エディタ編集を反映するための読み直し位置（1フレーム1グループずつ回す）
	size_t paramReloadCursor_ = 0;
#ifdef _DEBUG
	// パーティクルエディタで開いているグループ。ここだけは毎フレーム読み直す
	std::string liveEditGroup_;
#endif
	std::unordered_map<std::string, ParticleGroupGPU> particleGPU_;
	std::unordered_map<std::string, ParticleRenderState> renderStates_;
	std::unordered_map<std::string, std::unique_ptr<ParticleEmitter>> emitters_;
	std::unordered_map<std::string, std::unique_ptr<MeshShapeSampler>> meshSamplers_;

public:
	DirectXManager* GetDxManager() { return dxManager_; }
	SrvManager* GetSrvManager() { return srvManager_; }
	BaseCamera* GetCamera() { return camera_; }
	void SetCamera(BaseCamera* camera) { camera_ = camera; }

	const std::unordered_map<std::string, ParticleGroup>& GetParticleGroups() { return particleGroups_; }

#ifdef _DEBUG
	/// <summary>
	/// パーティクルエディタで編集中のグループを伝える
	/// </summary>
	void SetLiveEditGroup(const std::string& groupName) { liveEditGroup_ = groupName; }
#endif
	const std::unordered_map<std::string, std::unique_ptr<ParticleEmitter>>& GetEmitters() { return emitters_; }

	/// <summary>
	/// カーブを編集するためのアクセス(変更後は SaveParticleCurves() を呼ぶこと)
	/// </summary>
	ParticleCurves* GetParticleCurves(const std::string& groupName);
	/// <summary>カーブを保存する</summary>
	void SaveParticleCurves(const std::string& groupName);

	// VFX ファイル

	/// <summary>
	/// .vfx.json を読み、パーティクルグループとエミッターをまとめて登録する
	/// </summary>
	/// <returns>読めなければ false</returns>
	bool LoadVFX(const std::string& vfxName);

	/// <summary>
	/// 読み込み済みのVFXを .vfx.json へ書き戻す
	/// </summary>
	bool SaveVFX(const std::string& vfxName);

	/// <summary>
	/// 既存のエミッターを .vfx.json に書き出す
	/// </summary>
	bool ExportEmitterAsVFX(const std::string& emitterName, const std::string& vfxName);

	/// <summary>そのグループがどのVFXに属しているか。属していなければ nullptr</summary>
	const std::string* GetOwningVFX(const std::string& groupName) const;

	/// <summary>Resource/VFX/ にある .vfx.json の一覧</summary>
	std::vector<std::string> ListVFXNames() const;

private:
	/// <summary>VFX定義を組み立てる</summary>
	bool BuildVFXDefinition(const std::string& vfxName, const std::string& emitterName, VFXDefinition& outDefinition);

	// パーティクルグループ名 → .vfx.json の名前
	std::unordered_map<std::string, std::string> groupOwnerVFX_;
};

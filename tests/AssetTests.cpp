#include "Assets/Model.hpp"
#include "AxiomTestFramework.hpp"
#include "Core/Profile.hpp"

using namespace axm;

using TestBinaryAsset = AssetT<DynArray<u8>, AssetType::Binary>;

namespace
{
class TestAssetFactory : public AssetFactory
{
public:
	TestAssetFactory(vfspp::VirtualFileSystem& vfs) : AssetFactory(vfs, AssetType::Binary) {}

	NO_DISCARD AssetLoadResult LoadAsset(const Filesystem::path& path) const override
	{
		auto file = m_FileSystem.OpenFile(path.generic_string(), vfspp::IFile::FileMode::Read);
		if (!file)
		{
			return AssetLoadResult::Fail("File could not be opened");
		}
		DynArray<u8> data(file->Size());
		file->Read(data);
		file->Close();
		return AssetLoadResult{.m_Next = AXM_NEW(TestBinaryAsset, path, std::move(data))};
	}
	void UnloadAsset(Asset* asset) const override
	{
		// AssetManager owns and destroys the loaded asset after UnloadAsset returns.
		(void) asset;
	}
	void ProcessAssetTransient(AssetTransient* data) const override { (void) data; }
	~TestAssetFactory() override = default;
};

class FailAssetFactory : public AssetFactory
{
public:
	FailAssetFactory(vfspp::VirtualFileSystem& vfs) : AssetFactory(vfs, AssetType::Binary) {}

	NO_DISCARD AssetLoadResult LoadAsset(const Filesystem::path& path) const override
	{
		(void) path;
		return AssetLoadResult{.m_Next = AssetErrorMessage{.m_Message = "ERROR"}};
	}
	void UnloadAsset(Asset* asset) const override { (void) asset; }
	void ProcessAssetTransient(AssetTransient* data) const override { (void) data; }
	~FailAssetFactory() override = default;
};
}  // namespace
TestResult AssetManager_CanProvideFactory(AxiomEngine* e)
{
	const auto* factory = e->GetAssetManager().AddAssetFactory<AssetType::Binary, TestAssetFactory>();
	e->GetAssetManager().LoadAsset("/test_resources/test.bin", AssetType::Binary);

	AXM_TEST_ASSERT(factory, "BinaryAsset asset factory not invoked!");

	return TestResult::Pass();
}

TestResult AssetManager_CanLoadAsset(AxiomEngine* e)
{
	e->GetAssetManager().AddAssetFactory<AssetType::Binary, TestAssetFactory>();
	e->GetAssetManager().LoadAsset("/test_resources/test.bin", AssetType::Binary);

	while (e->GetAssetManager().AnyAssetsLoading())
	{
		e->GetAssetManager().Update();
	}

	const auto* binary = e->GetAssetManager().GetAsset<TestBinaryAsset>("/test_resources/test.bin");

	AXM_TEST_ASSERT(binary, "Could not load binary asset");
	AXM_TEST_ASSERT(binary->m_Data.size() == 16, "Binary Asset not expected size");
	AXM_TEST_ASSERT(binary->m_Data[0] == '0', "Expected first binary blob to be 0");
	AXM_TEST_ASSERT(binary->m_Data[15] == '1', "Expected last binary blob to be 1");

	return TestResult::Pass();
}

TestResult AssetManager_CanUnloadAsset(AxiomEngine* e)
{
	e->GetAssetManager().AddAssetFactory<AssetType::Binary, TestAssetFactory>();

	e->GetAssetManager().LoadAsset("/test_resources/test.bin", AssetType::Binary);

	while (e->GetAssetManager().AnyAssetsLoading())
	{
		e->GetAssetManager().Update();
	}

	const auto* binary = e->GetAssetManager().GetAsset<TestBinaryAsset>("/test_resources/test.bin");
	AXM_TEST_ASSERT(binary, "Binary Asset not valid");

	const auto handle = binary->m_Handle;

	e->GetAssetManager().UnloadAsset(handle);

	while (e->GetAssetManager().AnyAssetsUnloading())
	{
		e->GetAssetManager().Update();
	}

	binary = e->GetAssetManager().GetAsset<TestBinaryAsset>(handle);

	AXM_TEST_ASSERT(!binary, "Binary asset should not be valid, it has been unloaded")

	return TestResult::Pass();
}

TestResult AssetManager_CanProcessTransient(AxiomEngine* e)
{
	e->GetAssetManager().AddAssetFactory<AssetType::Texture, TextureAssetFactory>(*e->GetRenderer().m_GPU);

	e->GetAssetManager().LoadAsset("/test_resources/checkerboard.jpg", AssetType::Texture);

	AXM_TEST_ASSERT(e->GetAssetManager().AnyAssetsLoading(), "Texture load should have been enqueued");

	while (e->GetAssetManager().AnyAssetsLoading())
	{
		e->GetAssetManager().Update();
	}

	const auto* texture = e->GetAssetManager().GetAsset<TextureAsset>("/test_resources/checkerboard.jpg");

	AXM_TEST_ASSERT(texture, "Texture should be loaded after asset manager signals no more loading ops.")
	AXM_TEST_ASSERT(texture->m_Data.m_Valid, "a GPU Texture should have been allocated for this load");

	return TestResult::Pass();
}

TestResult AssetManager_NoFactoryForAssetType(AxiomEngine* e)
{
	e->GetAssetManager().LoadAsset("/test_resources/test.bin", AssetType::Audio);

	AXM_TEST_ASSERT(!e->GetAssetManager().AnyAssetsLoading(), "Load should not have been enqueued, no factory");

	return TestResult::Pass();
}

TestResult AssetManager_NonExistantAssetNotEnqueued(AxiomEngine* e)
{
	e->GetAssetManager().AddAssetFactory<AssetType::Texture, TextureAssetFactory>(*e->GetRenderer().m_GPU);
	e->GetAssetManager().LoadAsset("/test_resources/wrong.jpg", AssetType::Texture);

	AXM_TEST_ASSERT(!e->GetAssetManager().AnyAssetsLoading(),
	                "Texture load should not have been enqueued, file does not exist");

	return TestResult::Pass();
}

TestResult AssetManager_FailedFactoryDoesNotLoadAsset(AxiomEngine* e)
{
	e->GetAssetManager().AddAssetFactory<AssetType::Binary, FailAssetFactory>();
	e->GetAssetManager().LoadAsset("/test_resources/test.bin", AssetType::Binary);

	while (e->GetAssetManager().AnyAssetsLoading())
	{
		e->GetAssetManager().Update();
	}

	const auto* asset = e->GetAssetManager().GetAsset<TestBinaryAsset>("/test_resources/test.bin");

	AXM_TEST_ASSERT(!asset, "Failed asset load should not mark asset as loaded");

	return TestResult::Pass();
}

TestResult AssetManager_ModelAssetLoads(AxiomEngine* e)
{
	e->GetAssetManager().AddAssetFactory<AssetType::Model, ModelAssetFactory>(e->GetVK());
	e->GetAssetManager().AddAssetFactory<AssetType::Texture, TextureAssetFactory>(*e->GetRenderer().m_GPU);

	const auto handle = e->GetAssetManager().LoadAsset("/test_resources/sponza_low/Sponza.gltf", AssetType::Model);

	while (e->GetAssetManager().AnyAssetsLoading())
	{
		NAMED_SCOPE(AssetTickLoadingModel)
		e->GetAssetManager().Update();
	}

	const auto* asset = e->GetAssetManager().GetAsset<ModelAsset>(handle);

	AXM_TEST_ASSERT(asset, "Model Asset should be loaded");

	for (auto& material : asset->m_Data.m_Materials)
	{
		for (auto map : material.m_TextureMaps)
		{
			AXM_TEST_ASSERT(e->GetAssetManager().GetAsset(map.m_Handle),
			                "All associated textures should also be loaded");
		}
	}

	return TestResult::Pass();
}

AXM_BEGIN_TESTS("Asset Tests")

AXM_ADD_TEST(AssetManager_CanProvideFactory)
AXM_ADD_TEST(AssetManager_CanLoadAsset)
AXM_ADD_TEST(AssetManager_CanUnloadAsset)
AXM_ADD_TEST(AssetManager_CanProcessTransient)
AXM_ADD_TEST(AssetManager_NoFactoryForAssetType)
AXM_ADD_TEST(AssetManager_NonExistantAssetNotEnqueued)
AXM_ADD_TEST(AssetManager_FailedFactoryDoesNotLoadAsset)
AXM_ADD_TEST(AssetManager_ModelAssetLoads)
AXM_END_TESTS()

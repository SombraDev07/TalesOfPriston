#include "B3DEngine.h"
#include "B3DApplication.h"
#include "B3DSceneObject.h"
#include "B3DComponent.h"
#include "B3DScene.h"
#include "B3DInput.h"
#include "B3DResources.h"
#include "B3DRenderBeastPlugin.h"
#include "B3DJoltPlugin.h"
#include "B3DAudioFMODPlugin.h"
#include "B3DAnimationManager.h"
#include "Utility/ECS/B3DRegistry.h"

using namespace b3d;

class TalesOfPristonApplication : public Application
{
public:
	TalesOfPristonApplication()
		: Application(ApplicationType::Windowed)
	{ }

	void StartUp() override
	{
		// Register plugins
		PluginManager::Instance().LoadPlugin(GetBuiltinPluginPath("TucanoRenderBeast"));
		PluginManager::Instance().LoadPlugin(GetBuiltinPluginPath("TucanoJolt"));

		// Load initial scene
		auto& scene = SceneManager::Instance().LoadEmpty();
		mScene = scene.GetInternalPtr();

		// Create ECS registry
		// mRegistry = Registry();

		// Setup camera
		// ...
	}

	void Update() override
	{
		// Game loop
		// 1. Poll input
		// 2. Network receive
		// 3. Update ECS systems
		// 4. Render
	}

	void ShutDown() override
	{
		// Cleanup
	}

private:
	TShared<Scene> mScene;
	// Registry mRegistry;
};

int main(int argc, char** argv)
{
	TalesOfPristonApplication app;
	Application::StartUp(app);
	Application::Instance().RunMainLoop();
	Application::ShutDown();
	return 0;
}

#include <NoEngine/app/Application.h>
#include <NoEngine/core/Log/Log.h>

using namespace NoEngine;

class WindowSample : public Module {
public:
	void OnStartup(Application& app) override {
		m_app = &app;
		Log::Info("TEST");
	}

	void OnUpdate(double /*dt*/) override {
		const Input& in = m_app->GetInput();
		if (in.WasKeyPressed(Key::Escape)) m_app->RequestQuit();
	}
private:
	Application* m_app;
};

int main() {
	ApplicationConfig config;
	config.winDesc.title = "SAMPLE 1: WINDOW";

	Application app(config);
	app.AddModule(std::make_unique<WindowSample>());
	Log::Info("TEST1");
	return 	app.Run();
}
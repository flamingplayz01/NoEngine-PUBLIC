#include <NoEngine/app/Application.h>
#include <NoEngine/core/Log/Log.h>

using namespace NoEngine;

class WindowSample : public Module {
public:
	void OnStartup(Application& app) override {
		Log::Info("TEST");
	}
};

int main() {
	ApplicationConfig config;
	config.winDesc.title = "SAMPLE 1: WINDOW";

	Application app(config);
	Log::Info("TEST1");
	app.Run();
	return 0; 
}
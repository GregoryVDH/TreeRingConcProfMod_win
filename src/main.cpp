#include "ofMain.h"
#include "ofApp.h"


//========================================================================

int main(int argc, char * argv[]) {

	std::string jsonPath = "";
	if (argc > 1) {
		jsonPath = argv[1];
	}
	
	//Use ofGLFWWindowSettings for more options like multi-monitor fullscreen
	ofGLWindowSettings settings;
	settings.setSize(1500, 1500);
	glm::vec2 position(10, 30);
	settings.setPosition(position);
	settings.windowMode = OF_WINDOW; //can also be OF_FULLSCREEN
	
	auto window = ofCreateWindow(settings);
	auto app = make_shared<ofApp>();
	app->pathToInputData = jsonPath;

	ofRunApp(window, app);
	ofRunMainLoop();

}

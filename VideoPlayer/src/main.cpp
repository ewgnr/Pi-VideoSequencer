#include "ofMain.h"
#include "ofApp.h"

//========================================================================
int main( ){

	ofGLESWindowSettings settings;
	settings.glesVersion=2;
	settings.setSize(1280, 1024);
	settings.windowMode = OF_FULLSCREEN;
 
	auto window = ofCreateWindow(settings);
 
	ofRunApp(window, make_shared<ofApp>());
	ofRunMainLoop();
}

#include "ofMain.h"
#include "ofApp.h"

//========================================================================
int main( )
{
    ofGLFWWindowSettings settings;
    settings.setSize(1024, 768);       
    settings.setPosition(glm::vec2(0,0));
    settings.resizable = false;
    settings.visible = false;      
    settings.decorated = false;
    settings.windowMode = OF_WINDOW;

    auto window = ofCreateWindow(settings); 
    ofRunApp(window, std::make_shared<ofApp>());
    ofRunMainLoop();
}

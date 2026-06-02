#pragma once

#include "ofMain.h"
#include "ofxOsc.h"

#define RECEIVEPORT 9001

class ofApp : public ofBaseApp
{
public:
	void setup();
	void loadVideo(int index, int start, int stop);
	void update();
	void draw();

	void oscManager();
	void keyPressed(int key);
	void keyReleased(int key);
	void mouseMoved(int x, int y);
	void mouseDragged(int x, int y, int button);
	void mousePressed(int x, int y, int button);
	void mouseReleased(int x, int y, int button);
	void mouseEntered(int x, int y);
	void mouseExited(int x, int y);
	void windowResized(int w, int h);
	void dragEvent(ofDragInfo dragInfo);
	void gotMessage(ofMessage msg);

	std::shared_ptr<ofVideoPlayer> myMovie;

	ofShader shader;
	ofPlanePrimitive plane;

	bool playerInitialized = false;
	std::string pendingVideoPath;
	bool hasPendingVideo = false;

	std::vector<std::string> fileNames;

	bool metadataReady = false;
	int currentFramerate = 25;
	int countFilenames = 0;
	int startTime = 0;
	int stopTime = 10;
	int alphaValue = 0;
	int alphaValueVideoLoaded = 0;
	ofxOscReceiver receiver;

	const std::vector<std::string> fileLoader(const std::string& pPath)
	{
		std::vector<std::string> filePathAndName;

		for (const auto& entry : std::filesystem::directory_iterator(pPath))
		{
			if (entry.is_regular_file())
			{
				filePathAndName.push_back(pPath + entry.path().filename().string());
			}
		}

		std::sort(filePathAndName.begin(), filePathAndName.end());

		return filePathAndName;
	}
};

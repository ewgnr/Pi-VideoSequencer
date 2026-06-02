#pragma once

#include "ofMain.h"
#include "ofxOsc.h"

#define SENDPORT 9001
#define RECEIVEPORT 9000
#define LOCALHOST "127.0.0.1"

struct ClipEvent
{
	double startTime = 0;
    int device = 0;
    int movie = 0;
	int startSecond = 0;
	int endSecond = 0;
	int loop;
};

class ofApp : public ofBaseApp{

	public:
		void setup();
		void update();
		void handleLoopReset(int device);
		void draw();
		void loadScore();
		void triggerMessage(const ClipEvent& clip);

		void keyPressed(int key);
		void keyReleased(int key);
		void mouseMoved(int x, int y );
		void mouseDragged(int x, int y, int button);
		void mousePressed(int x, int y, int button);
		void mouseReleased(int x, int y, int button);
		void mouseEntered(int x, int y);
		void mouseExited(int x, int y);
		void windowResized(int w, int h);
		void dragEvent(ofDragInfo dragInfo);
		void gotMessage(ofMessage msg);

		std::vector<std::string> hosts = {
		    "127.0.0.1",
		    "192.168.0.101",
		    "192.168.0.102",
		    "192.168.0.103",
		    "192.168.0.104",
		    "192.168.0.105",
		    "192.168.0.106",
		    "192.168.0.107"
		};

		std::vector<ofxOscSender> sender;
		ofxOscReceiver receiver;

		std::ifstream inFile;

		std::unordered_map<int, std::vector<ClipEvent>> deviceClips;
		std::unordered_map<int, double> deviceDurations;
		std::unordered_map<int, int> nextClipIndex;
		std::unordered_map<int, std::chrono::steady_clock::time_point> deviceStartTime;

		double getDeviceElapsed(int device)
		{
		    auto now = std::chrono::steady_clock::now();
		    auto start = deviceStartTime[device];
		    return std::chrono::duration<double>(now - start).count();
		}
};

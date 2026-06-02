#include "ofApp.h"

void ofApp::setup()
{
	ofDisableArbTex();
	
	ofBackground(0);
	
	ofHideCursor();
	
	shader.load("shadersGL2/shader");
	std::cout << "GL2 / Version 120" << std::endl;

	myMovie = std::make_shared<ofVideoPlayer>();

	myMovie->load("movies/Clip_001.mp4");
	std::cout << "Movie Resolution: " << myMovie->getWidth() << " / " << myMovie->getHeight() << std::endl;

	plane.set(myMovie->getWidth(), myMovie->getHeight());
	plane.mapTexCoords(0, 0, myMovie->getWidth(), myMovie->getHeight());
	
	myMovie->setLoopState(OF_LOOP_NORMAL);
		
	receiver.setup(RECEIVEPORT);
	
	fileNames = fileLoader(ofToDataPath("movies/"));
	
	for (const auto& fN : fileNames)
	{
		std::cout << fN << std::endl;
	}
		
	std::cout << "Load " << fileNames.size() << " files from disc" << std::endl;
}

//--------------------------------------------------------------
void ofApp::loadVideo(int index, int start, int stop)
{
	countFilenames = index;
    startTime = std::max(0, start);
    stopTime  = std::max(startTime, stop);

	std::cout << "Loading video index: " << index << std::endl;
	std::cout << "start: " << start << " stop: " << stop << std::endl;

	if (countFilenames < 0 || countFilenames >= fileNames.size())
	{
		std::cout << "Invalid movie index " << countFilenames << std::endl;
		
		return;
	}

	pendingVideoPath = fileNames[countFilenames];
	hasPendingVideo = true;
}

//--------------------------------------------------------------
void ofApp::update()
{
    if (hasPendingVideo)
    {
        hasPendingVideo = false;

        if (myMovie)
        {
            myMovie->stop();
            myMovie->close();
        }

        myMovie = std::make_shared<ofVideoPlayer>();

        if (myMovie->load(pendingVideoPath))
        {
            myMovie->setLoopState(OF_LOOP_NORMAL);
            myMovie->play();
	    
	        alphaValue = 1.0;

            plane.set(myMovie->getWidth(), myMovie->getHeight());
            plane.mapTexCoords(0, 0, myMovie->getWidth(), myMovie->getHeight());

            metadataReady = false;
			currentFramerate = 0;
        }
    }

    if (myMovie && myMovie->isLoaded())
    {	
        myMovie->update();

        if (!metadataReady && myMovie->getDuration() > 0)
        {
            float duration = myMovie->getDuration();
            float totalFrames = myMovie->getTotalNumFrames();

            if (duration > 0 && totalFrames > 0)
            {
                currentFramerate = totalFrames / duration;
            }

            if (currentFramerate <= 0)
            {
                currentFramerate = 25;
            }

            int startFrame = std::max(1, (int)(startTime * currentFramerate));

            myMovie->setFrame(startFrame);

            metadataReady = true;

            std::cout << "metadataReady (start frame set)" << std::endl;
        }

        if (metadataReady)
        {
            int currentFrame = myMovie->getCurrentFrame();
            int stopFrame = stopTime * currentFramerate;

            if (currentFrame >= stopFrame)
            {
                std::cout << "Stop frame reached" << std::endl;

                myMovie->stop();
                alphaValue = 0.0f;
            }
        }
    }

    while (receiver.hasWaitingMessages())
    {
        ofxOscMessage m;
        receiver.getNextMessage(m);

        if (m.getAddress() == "/video_player/1")
        {
			if (m.getNumArgs() >= 3 &&
				m.getArgType(0) == OFXOSC_TYPE_INT32 &&
				m.getArgType(1) == OFXOSC_TYPE_INT32 &&
				m.getArgType(2) == OFXOSC_TYPE_INT32)
			{
				loadVideo(m.getArgAsInt(0), m.getArgAsInt(1), m.getArgAsInt(2));
			}
        }
    }
}

//--------------------------------------------------------------
void ofApp::draw()
{
    shader.begin();

    shader.setUniform2f("resolution", ofGetWidth(), ofGetHeight());
    shader.setUniform1f("alpha", (float)alphaValue);

    ofPushMatrix();
    ofTranslate(ofGetWidth() / 2, ofGetHeight() / 2);

	if (myMovie && myMovie->isLoaded() && myMovie->getTexture().isAllocated())
	{
        myMovie->getTexture().bind();
        plane.draw();
        myMovie->getTexture().unbind();
    }

    ofPopMatrix();

    shader.end();
}

//--------------------------------------------------------------
void ofApp::oscManager()
{
}

//--------------------------------------------------------------
void ofApp::keyPressed(int key)
{
	/*
	std::cout << "KEY PRESSED" << std::endl;

	countFilenames += 1;

	if (metadataReady)
	{
		loadVideo((countFilenames % fileNames.size()), 0, 5);
	}
*/
}

//--------------------------------------------------------------
void ofApp::keyReleased(int key){

}

//--------------------------------------------------------------
void ofApp::mouseMoved(int x, int y){

}

//--------------------------------------------------------------
void ofApp::mouseDragged(int x, int y, int button){

}

//--------------------------------------------------------------
void ofApp::mousePressed(int x, int y, int button){

}

//--------------------------------------------------------------
void ofApp::mouseReleased(int x, int y, int button){

}

//--------------------------------------------------------------
void ofApp::mouseEntered(int x, int y){

}

//--------------------------------------------------------------
void ofApp::mouseExited(int x, int y){

}

//--------------------------------------------------------------
void ofApp::windowResized(int w, int h){

}

//--------------------------------------------------------------
void ofApp::gotMessage(ofMessage msg){

}

//--------------------------------------------------------------
void ofApp::dragEvent(ofDragInfo dragInfo){ 

}

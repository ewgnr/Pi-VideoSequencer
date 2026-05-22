#include "ofApp.h"

//--------------------------------------------------------------
void ofApp::setup()
{
    for (size_t i = 0; i < hosts.size(); i++)
    {
        ofxOscSender temp_sender;

        temp_sender.setup(hosts[i], SENDPORT);

        sender.push_back(temp_sender);

        std::cout << "setup hosts " << hosts[i] << " send port " << SENDPORT << std::endl;
    }

    receiver.setup(RECEIVEPORT);

    loadScore();

    for (size_t i = 0; i < hosts.size(); i++)
    {
        int device = i + 1;

        deviceStartTime[device] = std::chrono::steady_clock::now();
        deviceClips[device];
    }
}

//--------------------------------------------------------------
void ofApp::update()
{
    for (auto& [device, clips] : deviceClips)
    {
        if (clips.empty())
            continue;

        double elapsed = getDeviceElapsed(device);
        double duration = deviceDurations[device];

        if (duration <= 0.0)
            continue;

        if (elapsed >= duration)
        {
            deviceStartTime[device] = std::chrono::steady_clock::now();
            nextClipIndex[device] = 0;
            elapsed = 0.0;
        }

        int& nextIndex = nextClipIndex[device];

        while (nextIndex < clips.size() && elapsed >= clips[nextIndex].startTime)
        {
            triggerMessage(clips[nextIndex]);

            nextIndex++;
        }
    }
}

//--------------------------------------------------------------
void ofApp::draw() {}

//--------------------------------------------------------------
void ofApp::loadScore()
{
    inFile.open("data/video_sequence.txt");

    if (!inFile.is_open())
    {
        std::cerr << "Unable to open score file." << std::endl;
        std::exit(1);
    }

    std::string line;

    // Skip header line
    std::getline(inFile, line);

    while (std::getline(inFile, line))
    {
        // Ignore empty lines
        if (line.empty())
        {
            continue;
        }

        std::stringstream ss(line);

        std::string token;

        ClipEvent clip;

        try
        {
            // START TIME
            std::getline(ss, token, ',');
            clip.startTime = std::stoi(token);

            // DEVICE
            std::getline(ss, token, ',');
            clip.device = std::stoi(token);

            // MOVIE
            std::getline(ss, token, ',');
            clip.movie = std::stoi(token);

            // START FRAME
            std::getline(ss, token, ',');
            clip.startFrame = std::stoi(token);

            // END FRAME
            std::getline(ss, token, ',');
            clip.endFrame = std::stoi(token);
        }
        catch (const std::exception& e)
        {
            std::cerr << "Error parsing line: "
                      << line << std::endl;

            continue;
        }

        int deviceIndex = clip.device;

        deviceClips[deviceIndex].push_back(clip);

        double clipDuration = clip.endFrame - clip.startFrame;
        double clipEndTime = clip.startTime + clipDuration;

        deviceDurations[deviceIndex] = std::max(
            deviceDurations[deviceIndex],
            clipEndTime
        );
    }

    inFile.close();

    for (auto& [device, clips] : deviceClips)
    {
        std::sort(clips.begin(), clips.end(),
            [](const ClipEvent& a, const ClipEvent& b)
            {
                return a.startTime < b.startTime;
            });
    }

    size_t total = 0;
    for (auto& [d, clips] : deviceClips)
        total += clips.size();

    std::cout << "Loaded " << total << " score events." << std::endl;
}

//--------------------------------------------------------------
void ofApp::triggerMessage(const ClipEvent& clip)
{
    ofxOscMessage m;

    std::string oscAddress = "/video_player/" + std::to_string(clip.device);

    m.setAddress(oscAddress);

    m.addIntArg(clip.movie);
    m.addIntArg(clip.startFrame);
    m.addIntArg(clip.endFrame);

    int senderIndex = clip.device - 1;

    if (senderIndex >= 0 && senderIndex < sender.size())
    {
        sender[senderIndex].sendMessage(m);

        std::cout << "[OSC] "
                  << oscAddress
                  << " | movie: " << clip.movie
                  << " | start: " << clip.startFrame
                  << " | end: " << clip.endFrame
                  << " | host: " << hosts[senderIndex]
                  << ":" << SENDPORT
                  << std::endl;
    }
    else
    {
        std::cerr << "[ERROR] Invalid sender index for device "
                  << clip.device
                  << std::endl;
    }
}

//--------------------------------------------------------------
void ofApp::keyPressed(int key){}
void ofApp::keyReleased(int key){}
void ofApp::mouseMoved(int x, int y ){}
void ofApp::mouseDragged(int x, int y, int button){}
void ofApp::mousePressed(int x, int y, int button){}
void ofApp::mouseReleased(int x, int y, int button){}
void ofApp::mouseEntered(int x, int y){}
void ofApp::mouseExited(int x, int y){}
void ofApp::windowResized(int w, int h){}
void ofApp::gotMessage(ofMessage msg){}
void ofApp::dragEvent(ofDragInfo dragInfo){}

#ifndef PLAYER_CAM_SYSTEM_H
#define PLAYER_CAM_SYSTEM_H

#include <string>
#include <vector>

// Forward declarations
class Player;
class Camera;
class InputHandler;
class PositionUI;
class AwarenessSystem;

// -------------------- PlayerCamController --------------------
class PlayerCamController {
private:
    bool isActive;
    std::string cameraMode; // "FIRST_PERSON" or "THIRD_PERSON"
    Camera* camera;
    Player* targetPlayer;

public:
    PlayerCamController();

    void enableCam(Player* player);
    void disableCam();
    void switchMode(const std::string& mode);
    void update();
};

// -------------------- Camera --------------------
class Camera {
private:
    float posX, posY, posZ;
    float pitch, yaw, zoom;

public:
    Camera();

    void followPlayer(const Player* player);
    void updateView();
};

// -------------------- Player --------------------
class Player {
private:
    std::string name;
    std::string position; // QB, WR, LB
    float stamina;

public:
    Player(std::string name, std::string position);

    void move(float x, float y);
    void performAction(const std::string& action);

    std::string getPosition() const;
};

// -------------------- InputHandler --------------------
class InputHandler {
private:
    std::string inputType; // keyboard/controller

public:
    InputHandler();

    void captureInput();
    void mapControls(Player* player);
};

// -------------------- PositionUI --------------------
class PositionUI {
private:
    std::vector<std::string> visibleElements;

public:
    PositionUI();

    void updateUI(const Player* player);
    void showHints(const std::string& position);
};

// -------------------- AwarenessSystem --------------------
class AwarenessSystem {
private:
    float fieldOfView;
    float pressureLevel;

public:
    AwarenessSystem();

    void calculateAwareness(const Player* player);
    void updateVision();
};

// -------------------- GameEngine --------------------
class GameEngine {
private:
    PlayerCamController* camController;
    InputHandler* inputHandler;
    AwarenessSystem* awarenessSystem;

public:
    GameEngine();

    void updateGame();
    void syncSystems();
};

#endif // PLAYER_CAM_SYSTEM_H
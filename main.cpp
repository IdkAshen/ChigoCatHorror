#include <iostream>
#include <cmath>
#include <string>
#include <limits>

// Structure to handle 3D math operations
struct Vector3 {
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;

    // Calculates the Euclidean distance between two points in 3D space
    float Distance(const Vector3& other) const {
        return std::sqrt(std::pow(x - other.x, 2) + 
                         std::pow(y - other.y, 2) + 
                         std::pow(z - other.z, 2));
    }

    // Normalizes a vector so its total length equals 1 (direction only)
    Vector3 Normalize() const {
        float length = std::sqrt(x * x + y * y + z * z);
        if (length == 0) return {0, 0, 0};
        return {x / length, y / length, z / length};
    }
};

int main() {
    // Game Boundaries (A 20x20x20 room)
    const float ROOM_LIMIT = 10.0f; 

    // Initial Entity Positions
    Vector3 player = {0.0f, 0.0f, 0.0f};    // Player starts at center
    Vector3 cat = {-8.0f, 0.0f, -8.0f};     // Cat starts in the corner

    // Movement Speeds (Units per turn)
    const float PLAYER_SPEED = 2.5f;
    const float CAT_SPEED = 2.0f;
    const float CATCH_RADIUS = 1.2f;

    int turnsSurvived = 0;
    bool isRunning = true;

    std::cout << "====================================================\n";
    std::cout << "          3D CAT CHASE SIMULATOR (C++ Edition)      \n";
    std::cout << "====================================================\n";
    std::cout << "A giant cat is hunting you in a 3D room!\n";
    std::cout << "The room limits span from -10 to +10 on X, Y, and Z axes.\n\n";

    while (isRunning) {
        turnsSurvived++;
        float distanceToCat = player.Distance(cat);

        // Display current game status
        std::cout << "\n--- TURN " << turnsSurvived << " ---\n";
        std::cout << "Your Position:   (" << player.x << ", " << player.y << ", " << player.z << ")\n";
        std::cout << "Cat's Position:  (" << cat.x << ", " << cat.y << ", " << cat.z << ")\n";
        std::cout << "Distance to Cat: " << distanceToCat << " meters\n\n";

        // Check lose condition before player moves
        if (distanceToCat <= CATCH_RADIUS) {
            std::cout << "GAME OVER! The cat pounced on you!\n";
            std::cout << "You survived for " << turnsSurvived - 1 << " turns.\n";
            isRunning = false;
            break;
            break;
        }

        // 1. Get Player Input for 3D Movement Vector
        Vector3 inputDir;
        std::cout << "Enter your movement vector (X Y Z) separated by spaces:\n";
        std::cout << "Example: '1 0 0' moves Right, '0 1 0' Jumps Up, '0 0 1' moves Forward\n> ";
        
        while (!(std::cin >> inputDir.x >> inputDir.y >> inputDir.z)) {
            std::cout << "Invalid input. Please enter three numbers: ";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }

        // 2. Process Player Movement
        Vector3 normalizedInput = inputDir.Normalize();
        player.x += normalizedInput.x * PLAYER_SPEED;
        player.y += normalizedInput.y * PLAYER_SPEED;
        player.z += normalizedInput.z * PLAYER_SPEED;

        // Keep player inside the room boundaries
        player.x = std::max(-ROOM_LIMIT, std::min(player.x, ROOM_LIMIT));
        player.y = std::max(-ROOM_LIMIT, std::min(player.y, ROOM_LIMIT));
        player.z = std::max(-ROOM_LIMIT, std::min(player.z, ROOM_LIMIT));

        // 3. Process Cat AI Movement (Chases the player's new position)
        Vector3 catDirection = {player.x - cat.x, player.y - cat.y, player.z - cat.z};
        Vector3 normalizedCatDir = catDirection.Normalize();

        cat.x += normalizedCatDir.x * CAT_SPEED;
        cat.y += normalizedCatDir.y * CAT_SPEED;
        cat.z += normalizedCatDir.z * CAT_SPEED;
    }

    return 0;
}

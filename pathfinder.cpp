#include <iostream>
#include <vector>
#include <queue>
#include <cmath>
#include <SFML/Graphics.hpp>
#include <map>

const int GRID_WIDTH = 50;
const int GRID_HEIGHT = 40;
const int CELL_SIZE = 20;
const int WINDOW_WIDTH = GRID_WIDTH * CELL_SIZE;
const int WINDOW_HEIGHT = GRID_HEIGHT * CELL_SIZE + 50;

struct Node {
    int row, col;
    int gCost;
    int hCost;
    int fCost;

    bool isObstacle = false;
    Node* parent = nullptr;

    bool isInOpenSet = false;
    bool isInClosedSet = false;

    Node(int r = 0, int c = 0) : row(r), col(c), gCost(INT_MAX), hCost(0), fCost(INT_MAX) {}

    void calculateFCost() {
        fCost = gCost + hCost;
    }

    void reset() {
        gCost = INT_MAX;
        hCost = 0;
        fCost = INT_MAX;
        parent = nullptr;
        isInOpenSet = false;
        isInClosedSet = false;
    }
};

struct CompareNode {
    bool operator()(const Node* a, const Node* b) const {
        return a->fCost > b->fCost;
    }
};

int heuristic(int r1, int c1, int r2, int c2) {
    return abs(r1 - r2) + abs(c1 - c2);
}

std::vector<Node*> reconstructPath(Node* endNode) {
    std::vector<Node*> path;
    Node* currentNode = endNode;
    while (currentNode != nullptr) {
        path.push_back(currentNode);
        currentNode = currentNode->parent;
    }
    std::reverse(path.begin(), path.end());
    return path;
}

int main() {
    sf::RenderWindow window(sf::VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT), "A* Pathfinding Visualizer");
    window.setFramerateLimit(60);

    sf::Font font;
    if (!font.loadFromFile("arial.ttf")) {
        std::cerr << "Error: Could not load font 'arial.ttf'. Make sure it's in the same directory." << std::endl;
    }
    sf::Text instructions;
    instructions.setFont(font);
    instructions.setCharacterSize(14);
    instructions.setFillColor(sf::Color::White);
    instructions.setPosition(10, GRID_HEIGHT * CELL_SIZE + 10);
    instructions.setString("LMB: Draw Obstacle | RMB: Erase | S: Set Start | E: Set End | Space: Run/Reset | C: Clear All");

    std::vector<std::vector<Node>> grid(GRID_HEIGHT, std::vector<Node>(GRID_WIDTH));
    for (int r = 0; r < GRID_HEIGHT; ++r) {
        for (int c = 0; c < GRID_WIDTH; ++c) {
            grid[r][c] = Node(r, c);
        }
    }

    Node* startNode = nullptr;
    Node* endNode = nullptr;
    std::vector<Node*> path;
    
    std::priority_queue<Node*, std::vector<Node*>, CompareNode> openList;
    bool searchRunning = false;
    bool searchCompleted = false;

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }

            sf::Vector2i mousePos = sf::Mouse::getPosition(window);
            int gridRow = mousePos.y / CELL_SIZE;
            int gridCol = mousePos.x / CELL_SIZE;

            if (gridRow >= 0 && gridRow < GRID_HEIGHT && gridCol >= 0 && gridCol < GRID_WIDTH) {
                if (sf::Mouse::isButtonPressed(sf::Mouse::Left)) {
                    Node& node = grid[gridRow][gridCol];
                    if (&node != startNode && &node != endNode) {
                        node.isObstacle = true;
                    }
                }
                if (sf::Mouse::isButtonPressed(sf::Mouse::Right)) {
                     grid[gridRow][gridCol].isObstacle = false;
                }
            }
            
            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::S && gridRow >= 0 && gridRow < GRID_HEIGHT && gridCol >= 0 && gridCol < GRID_WIDTH) {
                    if (startNode) startNode = nullptr;
                    startNode = &grid[gridRow][gridCol];
                    startNode->isObstacle = false;
                }

                if (event.key.code == sf::Keyboard::E && gridRow >= 0 && gridRow < GRID_HEIGHT && gridCol >= 0 && gridCol < GRID_WIDTH) {
                    if (endNode) endNode = nullptr;
                    endNode = &grid[gridRow][gridCol];
                    endNode->isObstacle = false;
                }

                if (event.key.code == sf::Keyboard::Space) {
                    if (startNode && endNode) {
                        path.clear();
                        searchCompleted = false;
                        while(!openList.empty()) openList.pop();
                        for(auto& row : grid) for(auto& node : row) node.reset();
                        
                        startNode->gCost = 0;
                        startNode->hCost = heuristic(startNode->row, startNode->col, endNode->row, endNode->col);
                        startNode->calculateFCost();
                        openList.push(startNode);
                        startNode->isInOpenSet = true;
                        searchRunning = true;
                    }
                }

                if (event.key.code == sf::Keyboard::C) {
                    startNode = nullptr;
                    endNode = nullptr;
                    path.clear();
                    searchRunning = false;
                    searchCompleted = false;
                    while(!openList.empty()) openList.pop();
                    for (auto& row : grid) {
                        for (auto& node : row) {
                            node.isObstacle = false;
                            node.reset();
                        }
                    }
                }
            }
        }

        if (searchRunning && !openList.empty()) {
            Node* currentNode = openList.top();
            openList.pop();
            
            currentNode->isInOpenSet = false;
            currentNode->isInClosedSet = true;

            if (currentNode == endNode) {
                path = reconstructPath(endNode);
                searchRunning = false;
                searchCompleted = true;
            } else {
                int dr[] = {-1, 1, 0, 0};
                int dc[] = {0, 0, -1, 1};

                for (int i = 0; i < 4; ++i) {
                    int neighborRow = currentNode->row + dr[i];
                    int neighborCol = currentNode->col + dc[i];

                    if (neighborRow >= 0 && neighborRow < GRID_HEIGHT && neighborCol >= 0 && neighborCol < GRID_WIDTH) {
                        Node& neighborNode = grid[neighborRow][neighborCol];
                        if (!neighborNode.isObstacle && !neighborNode.isInClosedSet) {
                            int tentativeGCost = currentNode->gCost + 1;
                            if (tentativeGCost < neighborNode.gCost) {
                                neighborNode.parent = currentNode;
                                neighborNode.gCost = tentativeGCost;
                                neighborNode.hCost = heuristic(neighborNode.row, neighborNode.col, endNode->row, endNode->col);
                                neighborNode.calculateFCost();
                                if (!neighborNode.isInOpenSet) {
                                    openList.push(&neighborNode);
                                    neighborNode.isInOpenSet = true;
                                }
                            }
                        }
                    }
                }
            }
        } else if (searchRunning && openList.empty()) {
            searchRunning = false;
            searchCompleted = true;
        }

        window.clear(sf::Color(50, 50, 50));

        for (int r = 0; r < GRID_HEIGHT; ++r) {
            for (int c = 0; c < GRID_WIDTH; ++c) {
                sf::RectangleShape cell(sf::Vector2f(CELL_SIZE - 1, CELL_SIZE - 1));
                cell.setPosition(c * CELL_SIZE, r * CELL_SIZE);
                
                Node& node = grid[r][c];

                cell.setFillColor(sf::Color(200, 200, 200));

                if (node.isObstacle) cell.setFillColor(sf::Color::Black);
                else if (node.isInOpenSet) cell.setFillColor(sf::Color(173, 216, 230));
                else if (node.isInClosedSet) cell.setFillColor(sf::Color(250, 128, 114));

                if (&node == startNode) cell.setFillColor(sf::Color::Green);
                if (&node == endNode) cell.setFillColor(sf::Color::Red);
                
                window.draw(cell);
            }
        }
        
        if(searchCompleted) {
            for(Node* pathNode : path) {
                if(pathNode != startNode && pathNode != endNode) {
                    sf::RectangleShape cell(sf::Vector2f(CELL_SIZE - 1, CELL_SIZE - 1));
                    cell.setPosition(pathNode->col * CELL_SIZE, pathNode->row * CELL_SIZE);
                    cell.setFillColor(sf::Color::Yellow);
                    window.draw(cell);
                }
            }
        }
        
        window.draw(instructions);

        window.display();
    }

    return 0;
}

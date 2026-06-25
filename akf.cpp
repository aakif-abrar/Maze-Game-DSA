#include <SFML/Graphics.hpp>
#include <vector>
#include <stack>
#include <queue>
#include <ctime>
#include <iostream>
#include <algorithm>
#include <climits>
#include <limits>
#include <cmath>
#include <iomanip>
#include <sstream>

using namespace std;

// constants (logical game coordinate system stays the same)
const int ROWS = 11;
const int COLS = 15;
const int CELL_SIZE = 50;
const int TOP_BAR_HEIGHT = 80;
const int SCREEN_W = COLS * CELL_SIZE;
const int SCREEN_H = ROWS * CELL_SIZE + TOP_BAR_HEIGHT;
const float WALL_THICKNESS = 12.0f;

// speed constants
const float PLAYER_MOVE_SPEED = 900.0f;
const float MAZE_GENERATION_SPEED = 0.001f;
const float PATH_VISUALIZATION_SPEED = 0.002f;

// colors for ui
const sf::Color COLOR_UI_TEXT = sf::Color(255, 215, 0);      // Gold
const sf::Color COLOR_UI_ACCENT = sf::Color(255, 165, 0);    // Orange-Gold
const sf::Color COLOR_BG_DARK = sf::Color(25, 25, 30);       // Dark background
const sf::Color COLOR_PANEL_BG = sf::Color(45, 45, 55, 240); // Semi-transparent panel
const sf::Color COLOR_PANEL_BORDER = sf::Color(80, 80, 90);  // Border
const sf::Color COLOR_SHADOW = sf::Color(0, 0, 0, 100);      // Shadow

// directions
const int DX[4] = {0, 1, 0, -1};
const int DY[4] = {-1, 0, 1, 0};

// game states
enum GameState
{
    STATE_GENERATING,
    STATE_PLAYING,
    STATE_ANALYZING,
    STATE_GAMEOVER
};

// point struct
struct Point
{
    int x, y;
    bool operator==(const Point &other) const { return x == other.x && y == other.y; }
    bool operator!=(const Point &other) const { return !(*this == other); }
    bool operator<(const Point &other) const
    {
        if (x != other.x)
            return x < other.x;
        return y < other.y;
    }
};

// cell struct
struct Cell
{
    int x, y;
    bool visited = false;
    bool walls[4] = {true, true, true, true};
    bool onStack = false;
    bool isHead = false;
    bool isPath = false;
    bool isProcessed = false;
};

// --- PARTICLE SYSTEM START ---
struct Particle
{
    sf::Vector2f position;
    sf::Vector2f velocity;
    float lifetime;
    float maxLifetime;
    sf::Color color;
};

class ParticleSystem
{
private:
    std::vector<Particle> particles;
    sf::VertexArray vertices;

public:
    ParticleSystem() : vertices(sf::Quads) {}

    void emit(sf::Vector2f center, int count, sf::Color color)
    {
        for (int i = 0; i < count; ++i)
        {
            float angle = (std::rand() % 360) * 3.14159f / 180.f;
            float speed = (std::rand() % 200) + 100.f; // Random speed

            Particle p;
            p.position = center;
            p.velocity = sf::Vector2f(std::cos(angle) * speed, std::sin(angle) * speed);
            p.maxLifetime = (std::rand() % 100) / 100.f + 0.5f; // 0.5 to 1.5 seconds
            p.lifetime = p.maxLifetime;
            p.color = color;
            particles.push_back(p);
        }
    }

    void update(float dt)
    {
        for (auto it = particles.begin(); it != particles.end();)
        {
            it->lifetime -= dt;
            if (it->lifetime <= 0)
            {
                it = particles.erase(it);
            }
            else
            {
                it->position += it->velocity * dt;
                // Add simple friction
                it->velocity *= 0.95f;
                ++it;
            }
        }
    }

    void draw(sf::RenderWindow &window)
    {
        vertices.clear();
        for (const auto &p : particles)
        {
            float ratio = p.lifetime / p.maxLifetime;
            sf::Color c = p.color;
            c.a = static_cast<sf::Uint8>(255 * ratio);

            float size = 4.0f * ratio; // Shrink as they die

            // Add Quad vertices
            vertices.append(sf::Vertex(p.position + sf::Vector2f(-size, -size), c));
            vertices.append(sf::Vertex(p.position + sf::Vector2f(size, -size), c));
            vertices.append(sf::Vertex(p.position + sf::Vector2f(size, size), c));
            vertices.append(sf::Vertex(p.position + sf::Vector2f(-size, size), c));
        }
        window.draw(vertices);
    }

    void clear()
    {
        particles.clear();
    }
};
// --- PARTICLE SYSTEM END ---

// coin class
class Coin
{
public:
    sf::Sprite sprite;
    bool collected = false;
    Point gridPos;
    int numFrames = 6;
    int frameWidth = 32, frameHeight = 32;
    int currentFrame = 0;
    float animationTimer = 0.0f;
    float timePerFrame = 0.1f;

    Coin() {}
    Coin(sf::Texture &tex, Point pos)
    {
        gridPos = pos;
        if (tex.getSize().x == 0)
        {
            frameWidth = 32;
            frameHeight = 32;
        }
        else
        {
            numFrames = 6;
            frameWidth = tex.getSize().x / numFrames;
            frameHeight = tex.getSize().y;
        }
        sprite.setTexture(tex);
        sprite.setTextureRect(sf::IntRect(0, 0, frameWidth, frameHeight));
        float scale = (frameWidth > 0) ? (35.0f / frameWidth) : 1.0f;
        sprite.setScale(scale, scale);
        updateSpritePosition();
    }
    void updateSpritePosition()
    {
        float scaleX = sprite.getScale().x;
        float scaleY = sprite.getScale().y;
        float w = frameWidth * scaleX;
        float h = frameHeight * scaleY;
        float px = gridPos.x * CELL_SIZE + (CELL_SIZE - w) / 2;
        float py = gridPos.y * CELL_SIZE + (CELL_SIZE - h) / 2 + TOP_BAR_HEIGHT;
        sprite.setPosition(px, py);
    }
    void update(float dt)
    {
        if (collected)
            return;
        animationTimer += dt;
        if (animationTimer >= timePerFrame)
        {
            animationTimer = 0.0f;
            currentFrame = (currentFrame + 1) % numFrames;
            sprite.setTextureRect(sf::IntRect(currentFrame * frameWidth, 0, frameWidth, frameHeight));
        }
    }
    void draw(sf::RenderWindow &window)
    {
        if (!collected)
            window.draw(sprite);
    }
};

// Modern Button Helper
struct SimpleButton
{
    sf::RectangleShape shape;
    sf::RectangleShape shadow; // Added shadow
    sf::Text label;
    bool isVisible;
    bool isHovered;

    // init button
    void init(float x, float y, float w, float h, string text, sf::Font &font, int fontSize)
    {
        // Shadow logic
        shadow.setSize(sf::Vector2f(w, h));
        shadow.setPosition(x + 4, y + 4);
        shadow.setFillColor(sf::Color(0, 0, 0, 100));

        // Main shape
        shape.setSize(sf::Vector2f(w, h));
        shape.setPosition(x, y);
        shape.setFillColor(sf::Color(60, 60, 70));
        shape.setOutlineThickness(1);
        shape.setOutlineColor(sf::Color(150, 150, 160));

        label.setFont(font);
        label.setString(text);
        label.setCharacterSize(fontSize);
        label.setFillColor(sf::Color(220, 220, 220));

        // math for center text
        sf::FloatRect textBounds = label.getLocalBounds();
        label.setOrigin(textBounds.left + textBounds.width / 2.0f, textBounds.top + textBounds.height / 2.0f);
        label.setPosition(x + w / 2.0f, y + h / 2.0f);

        isVisible = true;
        isHovered = false;
    }

    // update button hover state
    void update(sf::Vector2f mousePos)
    {
        if (!isVisible)
            return;

        isHovered = shape.getGlobalBounds().contains(mousePos);
        if (isHovered)
        {
            shape.setFillColor(sf::Color(80, 80, 90)); // Lighten on hover
            shape.setOutlineColor(COLOR_UI_TEXT);      // Gold border on hover
            label.setFillColor(sf::Color::White);
        }
        else
        {
            shape.setFillColor(sf::Color(60, 60, 70));
            shape.setOutlineColor(sf::Color(100, 100, 110));
            label.setFillColor(sf::Color(220, 220, 220));
        }
    }

    // check if clicked
    bool isClicked(sf::Vector2f mousePos)
    {
        if (!isVisible)
            return false;
        return shape.getGlobalBounds().contains(mousePos);
    }

    // draw button
    void draw(sf::RenderWindow &win)
    {
        if (!isVisible)
            return;
        win.draw(shadow);
        win.draw(shape);
        win.draw(label);
    }
};

// main game class
class MazeLevel
{
private:
    sf::RenderWindow *window;
    std::vector<Cell> grid;
    GameState currentState = STATE_GENERATING;
    bool isFullscreen = false;

    // Particles
    ParticleSystem particleSys;

    // assets
    sf::Texture floorTex, wallH, wallV, wallPost, coinTexture;
    sf::Texture doorClosedTex, doorOpenTex, playerTextures[4];
    sf::Sprite floorSprite, doorSprite, playerSprite;

    // buttons custom
    SimpleButton btnReset;
    SimpleButton btnShowResults;
    SimpleButton btnDialogRetry;
    SimpleButton btnDialogContinue;
    SimpleButton btnDialogCross;

    // player state
    int frameWidth = 86, frameHeight = 122;
    int currentFrame = 1, numFrames = 3;
    float animationSpeed = 0.1f, elapsedTime = 0.f;
    sf::Vector2f playerPos;

    // ui
    sf::Font font;
    sf::Text distText, titleText, statusText;
    sf::Text txtDialogTitle, txtDialogStats, txtDialogVerdict;
    sf::Clock gameClock;

    // logic
    Point exitGridPos;
    std::vector<Coin> coins;
    std::vector<Point> userPath;
    float totalDistanceTraveled = 0.0f;
    float optimalDistancePixels = 0.0f;
    bool doorIsOpen = false;
    bool gameWon = false;
    bool continuePressed = false;

    // generation visualization
    std::stack<Cell *> genStack;
    Cell *currentGenCell = nullptr;
    float genTimer = 0.0f;

    // analysis visualization
    struct SearchSegment
    {
        Point start;
        Point end;
        std::vector<Point> visitedOrder;
        std::vector<Point> finalPath;
        bool completed = false;
    };
    std::queue<SearchSegment> analysisQueue;
    std::vector<SearchSegment> allSegments;
    SearchSegment currentSegment;
    std::vector<Point> accumulatedPath;
    std::vector<Point> shortestCombinedPath;
    int vizIndex = 0;
    float vizTimer = 0.0f;

    // dialog
    bool dialogVisible = false;
    bool showOnlyShortest = false;

public:
    MazeLevel()
    {
        // Create a window sized to desktop but clamp to [1280..1920]x[720..1080],
        // then use a logical view of SCREEN_W x SCREEN_H so everything scales
        sf::VideoMode desktop = sf::VideoMode::getDesktopMode();
        unsigned int winW = desktop.width;
        unsigned int winH = desktop.height;

        // clamp
        if (winW < 1280)
            winW = 1280;
        if (winW > 1920)
            winW = 1920;
        if (winH < 720)
            winH = 720;
        if (winH > 1080)
            winH = 1080;

        window = new sf::RenderWindow(sf::VideoMode(winW, winH), "Maze Visualizer", sf::Style::Default);
        window->setFramerateLimit(60);

        // set logical view with letterbox to avoid stretching
        applyLetterboxView();

        // initialize grid
        grid.resize(ROWS * COLS);
        for (int y = 0; y < ROWS; y++)
        {
            for (int x = 0; x < COLS; x++)
            {
                grid[getIndex(x, y)].x = x;
                grid[getIndex(x, y)].y = y;
            }
        }

        loadAssets();
        std::srand(std::time(nullptr));
        initializeMazeGeneration();
    }

    ~MazeLevel()
    {
        delete window;
    }

    int getIndex(int x, int y)
    {
        if (x < 0 || y < 0 || x >= COLS || y >= ROWS)
            return -1;
        return x + y * COLS;
    }

    // Re-apply logical view with letterboxing according to current window size
    void applyLetterboxView()
    {
        sf::Vector2u ws = window->getSize();
        float windowRatio = (float)ws.x / (float)ws.y;
        float gameRatio = (float)SCREEN_W / (float)SCREEN_H;

        sf::View view(sf::FloatRect(0, 0, (float)SCREEN_W, (float)SCREEN_H));
        if (windowRatio > gameRatio)
        {
            // window is wider -> pillarbox
            float viewportWidth = gameRatio / windowRatio;
            view.setViewport(sf::FloatRect((1.0f - viewportWidth) / 2.0f, 0.0f, viewportWidth, 1.0f));
        }
        else
        {
            // window is taller -> letterbox
            float viewportHeight = windowRatio / gameRatio;
            view.setViewport(sf::FloatRect(0.0f, (1.0f - viewportHeight) / 2.0f, 1.0f, viewportHeight));
        }
        window->setView(view);
    }

    // assets
    void loadAssets()
    {
        // Fallback or load
        if (!floorTex.loadFromFile("assets/floor.png"))
        { /* handle error if needed */
        }

        floorTex.setRepeated(true);
        floorSprite.setTexture(floorTex);
        floorSprite.setTextureRect(sf::IntRect(0, 0, SCREEN_W, SCREEN_H - TOP_BAR_HEIGHT));
        floorSprite.setPosition(0, TOP_BAR_HEIGHT);

        wallH.loadFromFile("assets/wall_h.png");
        wallV.loadFromFile("assets/wall_v.png");
        wallPost.loadFromFile("assets/wall_post.png");
        coinTexture.loadFromFile("assets/coin_sheet.png");
        doorClosedTex.loadFromFile("assets/door_closed.png");
        doorOpenTex.loadFromFile("assets/door_open.png");
        doorSprite.setTexture(doorClosedTex);
        doorSprite.setScale(44.0f / 32.0f, 44.0f / 32.0f);

        playerTextures[0].loadFromFile("assets/upsprite.png");
        playerTextures[1].loadFromFile("assets/leftsprite.png");
        playerTextures[2].loadFromFile("assets/downsprite.png");
        playerTextures[3].loadFromFile("assets/rightsprite.png");
        playerSprite.setTexture(playerTextures[2]);
        playerSprite.setTextureRect(sf::IntRect(frameWidth, 0, frameWidth, frameHeight));
        playerSprite.setScale(0.35f, 0.35f);

        // UI Font
        if (!font.loadFromFile("fonts/serif_pixel-7.ttf"))
        {
        }

        // Set up Text Objects
        titleText.setFont(font);
        titleText.setCharacterSize(36); // Bigger title
        titleText.setFillColor(COLOR_UI_TEXT);
        titleText.setString("MAZE QUEST"); // Changed title for flair

        // Center Title
        sf::FloatRect tr = titleText.getLocalBounds();
        titleText.setOrigin(tr.width / 2, 0);
        titleText.setPosition(SCREEN_W / 2, 10);

        distText.setFont(font);
        distText.setCharacterSize(22);
        distText.setFillColor(sf::Color(200, 200, 220));
        distText.setPosition(20, 18);

        statusText.setFont(font);
        statusText.setCharacterSize(18);
        statusText.setFillColor(sf::Color(160, 160, 170));
        statusText.setPosition(20, 48);

        // Dialog Texts
        txtDialogTitle.setFont(font);
        txtDialogTitle.setCharacterSize(42);
        txtDialogTitle.setFillColor(COLOR_UI_TEXT);

        txtDialogStats.setFont(font);
        txtDialogStats.setCharacterSize(24);
        txtDialogStats.setFillColor(sf::Color::White);

        txtDialogVerdict.setFont(font);
        txtDialogVerdict.setCharacterSize(20);
        txtDialogVerdict.setFillColor(sf::Color(200, 200, 200));

        // Buttons
        btnReset.init(SCREEN_W - 120, 20, 100, 40, "RESET", font, 18);
        btnShowResults.init(SCREEN_W - 240, 20, 110, 40, "RESULTS", font, 18);
        btnShowResults.isVisible = false;

        float cx = SCREEN_W / 2;
        float cy = SCREEN_H / 2;

        btnDialogRetry.init(cx - 140, cy + 90, 120, 45, "RETRY", font, 20);
        btnDialogContinue.init(cx + 20, cy + 90, 120, 45, "NEXT", font, 20);

        // Cross button
        btnDialogCross.init(cx + 170, cy - 140, 35, 35, "X", font, 20);
        btnDialogCross.shape.setFillColor(sf::Color(180, 50, 50));
        btnDialogCross.shape.setOutlineColor(sf::Color(220, 60, 60));
    }

    void initializeMazeGeneration()
    {
        for (int i = 0; i < ROWS * COLS; i++)
        {
            grid[i].visited = false;
            grid[i].walls[0] = true;
            grid[i].walls[1] = true;
            grid[i].walls[2] = true;
            grid[i].walls[3] = true;
            grid[i].onStack = false;
            grid[i].isHead = false;
            grid[i].isPath = false;
            grid[i].isProcessed = false;
        }

        while (!genStack.empty())
            genStack.pop();

        currentGenCell = &grid[0];
        currentGenCell->visited = true;
        currentGenCell->onStack = true;
        currentGenCell->isHead = true;
        genStack.push(currentGenCell);
        genTimer = 0.0f;

        currentState = STATE_GENERATING;
        btnReset.isVisible = false;
    }

    // Thoroughly clear all runtime state related to the current maze so a fresh maze can be generated without overlap
    void clearMazeState()
    {
        // Clear generation stack and pointers
        while (!genStack.empty())
            genStack.pop();
        currentGenCell = nullptr;
        genTimer = 0.0f;

        // Clear analysis
        while (!analysisQueue.empty())
            analysisQueue.pop();
        allSegments.clear();
        accumulatedPath.clear();
        shortestCombinedPath.clear();
        vizIndex = 0;
        vizTimer = 0.0f;

        // Clear coins and user path
        coins.clear();
        userPath.clear();
        totalDistanceTraveled = 0.0f;
        optimalDistancePixels = 0.0f;

        // Reset door/player/flags
        doorIsOpen = false;
        doorSprite.setTexture(doorClosedTex);
        gameWon = false;
        dialogVisible = false;
        showOnlyShortest = false;
        continuePressed = false;
        btnShowResults.isVisible = false;
        btnReset.isVisible = false;

        // Reset particles
        particleSys.clear();

        // Reset per-cell flags (visited/walls/etc will be reinitialized in initializeMazeGeneration)
        for (auto &c : grid)
        {
            c.visited = false;
            c.onStack = false;
            c.isHead = false;
            c.isPath = false;
            c.isProcessed = false;
            c.walls[0] = c.walls[1] = c.walls[2] = c.walls[3] = true;
        }
    }

    void resetCurrentLevel()
    {
        playerPos = {(float)CELL_SIZE / 2, (float)CELL_SIZE / 2 + TOP_BAR_HEIGHT};
        playerSprite.setOrigin(frameWidth / 2, frameHeight / 2);
        playerSprite.setPosition(playerPos);
        userPath.clear();
        userPath.push_back({0, 0});
        totalDistanceTraveled = 0;
        for (auto &c : coins)
            c.collected = false;
        doorIsOpen = false;
        doorSprite.setTexture(doorClosedTex);
        while (!analysisQueue.empty())
            analysisQueue.pop();
        accumulatedPath.clear();
        allSegments.clear();
        shortestCombinedPath.clear();
        vizIndex = 0;
        dialogVisible = false;
        showOnlyShortest = false;
        continuePressed = false;
        btnShowResults.isVisible = false;

        btnReset.isVisible = (currentState == STATE_PLAYING);
        currentState = STATE_PLAYING;
    }

    // Regenerate maze with a clean slate: CLEAR everything relevant first
    void regenerateMaze()
    {
        clearMazeState();
        initializeMazeGeneration();
        dialogVisible = false;
    }

    void toggleFullscreen()
    {
        isFullscreen = !isFullscreen;
        if (isFullscreen)
        {
            sf::VideoMode dm = sf::VideoMode::getDesktopMode();
            window->create(dm, "Maze Visualizer", sf::Style::Fullscreen);
        }
        else
        {
            window->create(sf::VideoMode(1280, 720), "Maze Visualizer", sf::Style::Default);
        }
        window->setFramerateLimit(60);
        applyLetterboxView();
    }

    void updateMazeGeneration(float dt)
    {
        statusText.setString("Construction in progress...");
        genTimer += dt;
        if (genTimer >= MAZE_GENERATION_SPEED)
        {
            genTimer = 0;
            if (genStack.empty())
            {
                placeObjects();
                currentState = STATE_PLAYING;
                btnReset.isVisible = true;
                return;
            }
            Cell *current = genStack.top();
            current->isHead = true;
            std::vector<int> neighbors;
            int nx[4] = {0, 1, 0, -1};
            int ny[4] = {-1, 0, 1, 0};
            for (int i = 0; i < 4; i++)
            {
                int idx = getIndex(current->x + nx[i], current->y + ny[i]);
                if (idx != -1 && !grid[idx].visited)
                    neighbors.push_back(i);
            }
            if (!neighbors.empty())
            {
                int nextDir = neighbors[std::rand() % neighbors.size()];
                int nextIdx = getIndex(current->x + nx[nextDir], current->y + ny[nextDir]);
                Cell *next = &grid[nextIdx];
                current->walls[nextDir] = false;
                next->walls[(nextDir + 2) % 4] = false;
                current->isHead = false;
                next->visited = true;
                next->onStack = true;
                next->isHead = true;
                genStack.push(next);
            }
            else
            {
                current->isHead = false;
                current->onStack = false;
                current->isProcessed = true;
                genStack.pop();
                if (!genStack.empty())
                    genStack.top()->isHead = true;
            }
        }
    }

    void placeObjects()
    {
        playerPos = {(float)CELL_SIZE / 2, (float)CELL_SIZE / 2 + TOP_BAR_HEIGHT};
        playerSprite.setOrigin(frameWidth / 2, frameHeight / 2);
        playerSprite.setPosition(playerPos);
        userPath.clear();
        userPath.push_back({0, 0});
        exitGridPos = {COLS - 1, ROWS - 1};
        float dx = exitGridPos.x * CELL_SIZE + (CELL_SIZE - doorSprite.getGlobalBounds().width) / 2;
        float dy = exitGridPos.y * CELL_SIZE + TOP_BAR_HEIGHT + 2;
        doorSprite.setPosition(dx, dy);
        coins.clear();
        int coinsPlaced = 0;
        while (coinsPlaced < 3)
        {
            int cx = std::rand() % COLS;
            int cy = std::rand() % ROWS;
            Point p = {cx, cy};
            if ((p.x != 0 || p.y != 0) && p != exitGridPos)
            {
                bool exists = false;
                for (auto &c : coins)
                    if (c.gridPos == p)
                        exists = true;
                if (!exists)
                {
                    coins.emplace_back(coinTexture, p);
                    coinsPlaced++;
                }
            }
        }
        for (auto &c : coins)
            c.updateSpritePosition();
    }

    SearchSegment prepareDijkstraSegment(Point start, Point end)
    {
        SearchSegment seg;
        seg.start = start;
        seg.end = end;
        std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>, std::greater<std::pair<int, int>>> pq;
        std::vector<int> dist(ROWS * COLS, INT_MAX);
        std::vector<int> parent(ROWS * COLS, -1);
        int startIdx = getIndex(start.x, start.y);
        int endIdx = getIndex(end.x, end.y);
        dist[startIdx] = 0;
        pq.push({0, startIdx});
        while (!pq.empty())
        {
            int d = pq.top().first;
            int u = pq.top().second;
            pq.pop();
            if (d > dist[u])
                continue;
            seg.visitedOrder.push_back({u % COLS, u / COLS});
            if (u == endIdx)
            {
                int curr = endIdx;
                while (curr != -1)
                {
                    seg.finalPath.push_back({curr % COLS, curr / COLS});
                    curr = parent[curr];
                }
                std::reverse(seg.finalPath.begin(), seg.finalPath.end());
                break;
            }
            int ux = u % COLS;
            int uy = u / COLS;
            Cell &cell = grid[u];
            for (int i = 0; i < 4; i++)
            {
                if (!cell.walls[i])
                {
                    int nx = ux + DX[i];
                    int ny = uy + DY[i];
                    int v = getIndex(nx, ny);
                    if (v != -1 && dist[u] + 1 < dist[v])
                    {
                        dist[v] = dist[u] + 1;
                        parent[v] = u;
                        pq.push({dist[v], v});
                    }
                }
            }
        }
        return seg;
    }

    float calculatePathDistance(const std::vector<Point> &path)
    {
        if (path.size() <= 1)
            return 0.0f;
        return (path.size() - 1) * CELL_SIZE;
    }

    std::vector<SearchSegment> findOptimalPathWithAllPermutations()
    {
        std::vector<Point> targets;
        for (auto &c : coins)
            targets.push_back(c.gridPos);

        std::vector<std::vector<Point>> permutations;
        std::sort(targets.begin(), targets.end());
        do
        {
            permutations.push_back(targets);
        } while (std::next_permutation(targets.begin(), targets.end()));

        float minTotalDistance = std::numeric_limits<float>::max();
        std::vector<SearchSegment> bestSegments;

        for (const auto &perm : permutations)
        {
            std::vector<SearchSegment> currentSegments;
            float totalDistance = 0.0f;
            Point current = {0, 0};
            std::vector<Point> pathPoints = perm;
            pathPoints.push_back(exitGridPos);

            bool validPath = true;
            for (const Point &target : pathPoints)
            {
                SearchSegment seg = prepareDijkstraSegment(current, target);
                if (seg.finalPath.empty())
                {
                    validPath = false;
                    break;
                }
                currentSegments.push_back(seg);
                totalDistance += calculatePathDistance(seg.finalPath);
                current = target;
            }

            if (validPath && totalDistance < minTotalDistance)
            {
                minTotalDistance = totalDistance;
                bestSegments = currentSegments;
            }
        }

        optimalDistancePixels = minTotalDistance;
        return bestSegments;
    }

    void startAnalysis()
    {
        currentState = STATE_ANALYZING;
        optimalDistancePixels = 0;
        while (!analysisQueue.empty())
            analysisQueue.pop();
        allSegments.clear();
        accumulatedPath.clear();
        shortestCombinedPath.clear();
        vizIndex = 0;
        dialogVisible = false;
        showOnlyShortest = false;
        btnReset.isVisible = false;

        for (auto &c : coins)
        {
            c.collected = false;
            c.updateSpritePosition();
        }

        std::vector<SearchSegment> optimalSegments = findOptimalPathWithAllPermutations();
        for (const auto &seg : optimalSegments)
        {
            analysisQueue.push(seg);
            allSegments.push_back(seg);
        }

        if (!analysisQueue.empty())
        {
            currentSegment = analysisQueue.front();
            analysisQueue.pop();
            vizIndex = 0;
        }
    }

    void updateAnalysis(float dt)
    {
        statusText.setString("Computing Optimal Trajectory...");
        vizTimer += dt;
        for (auto &c : coins)
            c.update(dt);

        if (vizTimer > PATH_VISUALIZATION_SPEED)
        {
            vizTimer = 0;
            vizIndex++;
            if (vizIndex >= (int)currentSegment.visitedOrder.size())
            {
                for (auto p : currentSegment.finalPath)
                    accumulatedPath.push_back(p);
                if (!analysisQueue.empty())
                {
                    currentSegment = analysisQueue.front();
                    analysisQueue.pop();
                    vizIndex = 0;
                }
                else
                {
                    currentState = STATE_GAMEOVER;
                    statusText.setString("Analysis Complete.");
                    shortestCombinedPath.clear();
                    for (size_t i = 0; i < allSegments.size(); ++i)
                    {
                        for (auto &p : allSegments[i].finalPath)
                        {
                            if (shortestCombinedPath.empty() || shortestCombinedPath.back() != p)
                                shortestCombinedPath.push_back(p);
                        }
                    }
                    showOnlyShortest = true;
                    accumulatedPath.clear();
                    currentSegment.visitedOrder.clear();

                    btnShowResults.isVisible = true;
                    dialogVisible = true;
                    btnReset.isVisible = true;
                }
            }
        }
    }

    bool checkCollision(sf::Vector2f newPos)
    {
        float hitboxW = 8.0f;
        float hitboxH = 6.0f;
        float feetY = newPos.y + 5.0f;
        float hitboxX = newPos.x - hitboxW / 2;
        float hitboxY = feetY - hitboxH;
        sf::FloatRect box(hitboxX, hitboxY, hitboxW, hitboxH);
        if (newPos.x < 0 || newPos.y < TOP_BAR_HEIGHT || newPos.x > COLS * CELL_SIZE || newPos.y > ROWS * CELL_SIZE + TOP_BAR_HEIGHT)
            return true;
        int gx = (int)(newPos.x / CELL_SIZE);
        int gy = (int)((newPos.y - TOP_BAR_HEIGHT) / CELL_SIZE);
        for (int cy = gy - 1; cy <= gy + 1; cy++)
        {
            for (int cx = gx - 1; cx <= gx + 1; cx++)
            {
                int idx = getIndex(cx, cy);
                if (idx == -1)
                    continue;
                Cell &c = grid[idx];
                float px = c.x * CELL_SIZE;
                float py = c.y * CELL_SIZE + TOP_BAR_HEIGHT;
                if (c.walls[0] && box.intersects(sf::FloatRect(px, py, CELL_SIZE, WALL_THICKNESS)))
                    return true;
                if (c.walls[1] && box.intersects(sf::FloatRect(px + CELL_SIZE - WALL_THICKNESS, py, WALL_THICKNESS, CELL_SIZE)))
                    return true;
                if (c.walls[2] && box.intersects(sf::FloatRect(px, py + CELL_SIZE - WALL_THICKNESS, CELL_SIZE, WALL_THICKNESS)))
                    return true;
                if (c.walls[3] && box.intersects(sf::FloatRect(px, py, WALL_THICKNESS, CELL_SIZE)))
                    return true;
            }
        }
        return false;
    }

    void updatePlaying(float dt)
    {
        statusText.setString("Mission: Collect all coins & reach exit");
        sf::Vector2f move(0.f, 0.f);
        char movingDir = ' ';
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::W))
        {
            move.y = -1;
            movingDir = 'w';
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::S))
        {
            move.y = 1;
            movingDir = 's';
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::A))
        {
            move.x = -1;
            movingDir = 'a';
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::D))
        {
            move.x = 1;
            movingDir = 'd';
        }

        bool moved = false;
        if (move.x != 0 || move.y != 0)
        {
            move.x *= PLAYER_MOVE_SPEED * dt;
            move.y *= PLAYER_MOVE_SPEED * dt;
            if (!checkCollision({playerPos.x + move.x, playerPos.y}))
            {
                totalDistanceTraveled += std::abs(move.x);
                playerPos.x += move.x;
                moved = true;
            }
            if (!checkCollision({playerPos.x, playerPos.y + move.y}))
            {
                totalDistanceTraveled += std::abs(move.y);
                playerPos.y += move.y;
                moved = true;
            }
            int gx = (int)(playerPos.x / CELL_SIZE);
            int gy = (int)((playerPos.y - TOP_BAR_HEIGHT) / CELL_SIZE);
            if (userPath.empty() || userPath.back().x != gx || userPath.back().y != gy)
                userPath.push_back({gx, gy});
            if (movingDir == 'w')
                playerSprite.setTexture(playerTextures[0]);
            if (movingDir == 's')
                playerSprite.setTexture(playerTextures[2]);
            if (movingDir == 'a')
                playerSprite.setTexture(playerTextures[1]);
            if (movingDir == 'd')
                playerSprite.setTexture(playerTextures[3]);
            if (moved)
            {
                elapsedTime += dt;
                if (elapsedTime > animationSpeed)
                {
                    currentFrame = (currentFrame + 1) % numFrames;
                    playerSprite.setTextureRect(sf::IntRect(currentFrame * frameWidth, 0, frameWidth, frameHeight));
                    elapsedTime = 0;
                }
            }
            else
            {
                currentFrame = 1;
                playerSprite.setTextureRect(sf::IntRect(currentFrame * frameWidth, 0, frameWidth, frameHeight));
            }
        }
        else
        {
            currentFrame = 1;
            playerSprite.setTextureRect(sf::IntRect(currentFrame * frameWidth, 0, frameWidth, frameHeight));
        }

        playerSprite.setPosition(playerPos);
        for (auto &c : coins)
            c.update(dt);

        int gx = (int)(playerPos.x / CELL_SIZE);
        int gy = (int)((playerPos.y - TOP_BAR_HEIGHT) / CELL_SIZE);
        Point gridPos = {gx, gy};
        int coinsLeft = 0;
        for (auto &c : coins)
        {
            if (!c.collected)
            {
                if (c.gridPos == gridPos)
                {
                    c.collected = true;
                    // Trigger particle explosion here!
                    sf::Vector2f centerPos = c.sprite.getPosition() + sf::Vector2f(16, 16);
                    particleSys.emit(centerPos, 30, sf::Color(255, 215, 0)); // 30 gold particles
                }
                else
                    coinsLeft++;
            }
        }
        if (coinsLeft == 0 && !doorIsOpen)
        {
            doorIsOpen = true;
            doorSprite.setTexture(doorOpenTex);
        }
        if (doorIsOpen && gridPos == exitGridPos)
        {
            startAnalysis();
        }

        totalDistanceTraveled = (userPath.size() - 1) * CELL_SIZE;
        distText.setString("Distance: " + std::to_string((int)totalDistanceTraveled));
    }

    void update()
    {
        float dt = gameClock.restart().asSeconds();

        // Update particles always
        particleSys.update(dt);

        if (currentState == STATE_GENERATING)
            updateMazeGeneration(dt);
        else if (currentState == STATE_PLAYING)
            updatePlaying(dt);
        else if (currentState == STATE_ANALYZING)
            updateAnalysis(dt);

        sf::Vector2i pixel = sf::Mouse::getPosition(*window);
        sf::Vector2f world = window->mapPixelToCoords(pixel);

        if (btnReset.isVisible)
            btnReset.update(world);
        if (btnShowResults.isVisible)
            btnShowResults.update(world);

        if (dialogVisible)
        {
            btnDialogCross.update(world);
            btnDialogContinue.update(world);
            if (currentState == STATE_GAMEOVER)
            {
                btnDialogRetry.update(world);
            }
        }

        if (sf::Mouse::isButtonPressed(sf::Mouse::Left))
        {
            if (dialogVisible)
            {
                if (btnDialogCross.isClicked(world))
                {
                    dialogVisible = false;
                }
                else if (currentState == STATE_GAMEOVER && btnDialogRetry.isClicked(world))
                {
                    // Use the robust regenerate that fully clears the previous maze
                    regenerateMaze();
                }
                else if (btnDialogContinue.isClicked(world))
                {
                    continuePressed = true;
                }
            }
            else
            {
                if (btnReset.isVisible && btnReset.isClicked(world))
                {
                    resetCurrentLevel();
                }
                if (btnShowResults.isVisible && btnShowResults.isClicked(world))
                {
                    dialogVisible = true;
                }
            }
        }
    }

    // Helper to draw modern UI boxes
    void drawUIBox(float x, float y, float w, float h, sf::Color bgColor, sf::RenderWindow &win)
    {
        // Shadow
        sf::RectangleShape shadow(sf::Vector2f(w, h));
        shadow.setPosition(x + 5, y + 5);
        shadow.setFillColor(COLOR_SHADOW);
        win.draw(shadow);

        // Main Box
        sf::RectangleShape box(sf::Vector2f(w, h));
        box.setPosition(x, y);
        box.setFillColor(bgColor);
        box.setOutlineThickness(2);
        box.setOutlineColor(COLOR_PANEL_BORDER);
        win.draw(box);
    }

    void render()
    {
        window->clear(sf::Color(20, 20, 25)); // Slightly bluish dark bg

        // --- DRAW TOP UI BAR (GOD UI) ---
        // Draw main bar background
        sf::RectangleShape topBarBg(sf::Vector2f(SCREEN_W, TOP_BAR_HEIGHT));
        topBarBg.setFillColor(sf::Color(35, 35, 40));
        topBarBg.setOutlineThickness(2);
        topBarBg.setOutlineColor(sf::Color(60, 60, 70));
        window->draw(topBarBg);

        // Draw decorative lines
        sf::RectangleShape accentLine(sf::Vector2f(SCREEN_W, 4));
        accentLine.setPosition(0, TOP_BAR_HEIGHT - 4);
        accentLine.setFillColor(COLOR_UI_ACCENT);
        window->draw(accentLine);

        window->draw(titleText);
        window->draw(distText);
        window->draw(statusText);

        if (btnReset.isVisible)
            btnReset.draw(*window);
        if (btnShowResults.isVisible)
            btnShowResults.draw(*window);

        // --- DRAW GAME WORLD ---
        window->draw(floorSprite);
        sf::RectangleShape cellRect(sf::Vector2f((float)CELL_SIZE, (float)CELL_SIZE));

        // Draw walls/grid logic
        if (currentState == STATE_GENERATING)
        {
            // Maze Gen rendering remains EXACTLY as requested (colors unchanged)
            for (const auto &cell : grid)
            {
                if (!cell.visited)
                {
                    cellRect.setFillColor(sf::Color(30, 30, 30, 200));
                    cellRect.setPosition((float)cell.x * CELL_SIZE, (float)cell.y * CELL_SIZE + TOP_BAR_HEIGHT);
                    window->draw(cellRect);
                }
                else if (cell.onStack)
                {
                    cellRect.setFillColor(sf::Color(0, 100, 255, 150));
                    cellRect.setPosition((float)cell.x * CELL_SIZE, (float)cell.y * CELL_SIZE + TOP_BAR_HEIGHT);
                    window->draw(cellRect);
                }
                else if (cell.isProcessed)
                {
                    cellRect.setFillColor(sf::Color(100, 150, 255, 100));
                    cellRect.setPosition((float)cell.x * CELL_SIZE, (float)cell.y * CELL_SIZE + TOP_BAR_HEIGHT);
                    window->draw(cellRect);
                }

                if (cell.isHead)
                {
                    cellRect.setFillColor(sf::Color(0, 255, 0, 180));
                    cellRect.setPosition((float)cell.x * CELL_SIZE, (float)cell.y * CELL_SIZE + TOP_BAR_HEIGHT);
                    window->draw(cellRect);
                }
            }
        }

        // Draw Walls (Common for all states)
        sf::Sprite sH(wallH), sV(wallV), sP(wallPost);
        for (int i = 0; i < ROWS * COLS; i++)
        {
            Cell &c = grid[i];
            // Only draw walls if visited or in playing mode
            if (currentState == STATE_GENERATING && !c.visited && !c.isHead && !c.onStack)
                continue;

            int px = c.x * CELL_SIZE;
            int py = c.y * CELL_SIZE + TOP_BAR_HEIGHT;
            sP.setPosition((float)px, (float)py);
            window->draw(sP);
            if (c.walls[0])
            {
                sH.setPosition((float)px, (float)py);
                sH.setTextureRect(sf::IntRect(0, 0, CELL_SIZE, 12));
                window->draw(sH);
            }
            if (c.walls[3])
            {
                sV.setPosition((float)px, (float)py);
                sV.setTextureRect(sf::IntRect(0, 0, 12, CELL_SIZE));
                window->draw(sV);
            }
            // Right/Bottom edges
            if (c.x == COLS - 1 && c.walls[1])
            {
                sV.setPosition((float)px + CELL_SIZE - 12, (float)py);
                sV.setTextureRect(sf::IntRect(0, 0, 12, CELL_SIZE));
                window->draw(sV);
                sP.setPosition((float)px + CELL_SIZE - 12, (float)py);
                window->draw(sP);
            }
            if (c.y == ROWS - 1 && c.walls[2])
            {
                sH.setPosition((float)px, (float)py + CELL_SIZE - 12);
                sH.setTextureRect(sf::IntRect(0, 0, CELL_SIZE, 12));
                window->draw(sH);
                sP.setPosition((float)px, (float)py + CELL_SIZE - 12);
                window->draw(sP);
            }
            if (c.x == COLS - 1 && c.y == ROWS - 1)
            {
                sP.setPosition((float)px + CELL_SIZE - 12, (float)py + CELL_SIZE - 12);
                window->draw(sP);
            }
        }

        if (currentState != STATE_GENERATING)
            window->draw(doorSprite);

        // analysis visualization colors UNCHANGED
        if (currentState == STATE_ANALYZING || currentState == STATE_GAMEOVER)
        {
            if (!showOnlyShortest)
            {
                cellRect.setFillColor(sf::Color(0, 255, 0, 100));
                for (auto p : accumulatedPath)
                {
                    cellRect.setPosition((float)p.x * CELL_SIZE, (float)p.y * CELL_SIZE + TOP_BAR_HEIGHT);
                    window->draw(cellRect);
                }
                cellRect.setFillColor(sf::Color(0, 50, 200, 100));
                int limit = (vizIndex < (int)currentSegment.visitedOrder.size()) ? vizIndex : (int)currentSegment.visitedOrder.size();
                for (int i = 0; i < limit; i++)
                {
                    Point p = currentSegment.visitedOrder[i];
                    cellRect.setPosition((float)p.x * CELL_SIZE, (float)p.y * CELL_SIZE + TOP_BAR_HEIGHT);
                    window->draw(cellRect);
                }
            }

            sf::CircleShape dot(4);
            dot.setFillColor(sf::Color::Red);
            for (const auto &p : userPath)
            {
                dot.setPosition((float)p.x * CELL_SIZE + 20, (float)p.y * CELL_SIZE + 20 + TOP_BAR_HEIGHT);
                window->draw(dot);
            }
        }

        // coins
        for (auto &c : coins)
            c.draw(*window);

        // Particles (Drawn on top of coins)
        particleSys.draw(*window);

        // player
        if (currentState == STATE_PLAYING)
            window->draw(playerSprite);

        // shortest path
        if (!shortestCombinedPath.empty() && showOnlyShortest)
        {
            sf::VertexArray pathLines(sf::LinesStrip, shortestCombinedPath.size());
            for (size_t i = 0; i < shortestCombinedPath.size(); i++)
            {
                Point p = shortestCombinedPath[i];
                pathLines[i].position = sf::Vector2f(
                    p.x * CELL_SIZE + CELL_SIZE / 2,
                    p.y * CELL_SIZE + TOP_BAR_HEIGHT + CELL_SIZE / 2);
                pathLines[i].color = sf::Color(255, 255, 0, 200);
            }
            window->draw(pathLines);

            cellRect.setFillColor(sf::Color(255, 255, 0, 80));
            for (auto &p : shortestCombinedPath)
            {
                cellRect.setPosition((float)p.x * CELL_SIZE, (float)p.y * CELL_SIZE + TOP_BAR_HEIGHT);
                window->draw(cellRect);
            }
        }

        // --- GENERATION POPUP ---
        if (currentState == STATE_GENERATING)
        {
            float popupW = 300;
            float popupH = 60;
            float popupX = (SCREEN_W - popupW) / 2;
            float popupY = SCREEN_H - 80;

            drawUIBox(popupX, popupY, popupW, popupH, COLOR_PANEL_BG, *window);

            sf::Text genText;
            genText.setFont(font);
            genText.setString("Generating Maze...");
            genText.setCharacterSize(24);
            genText.setFillColor(COLOR_UI_TEXT);
            sf::FloatRect gb = genText.getLocalBounds();
            genText.setOrigin(gb.width / 2, gb.height / 2);
            genText.setPosition(popupX + popupW / 2, popupY + popupH / 2 - 4);
            window->draw(genText);
        }

        // --- RESULTS DIALOG (GOD UI) ---
        if (dialogVisible)
        {
            // Dim background
            sf::RectangleShape dimmer(sf::Vector2f(SCREEN_W, SCREEN_H));
            dimmer.setFillColor(sf::Color(0, 0, 0, 180));
            window->draw(dimmer);

            float boxW = 420;
            float boxH = 340;
            float boxX = (SCREEN_W - boxW) / 2;
            float boxY = (SCREEN_H - boxH) / 2;

            drawUIBox(boxX, boxY, boxW, boxH, COLOR_PANEL_BG, *window);

            // title logic
            float efficiency = (totalDistanceTraveled > 0) ? (optimalDistancePixels / totalDistanceTraveled) * 100.0f : 0;
            if (efficiency > 100.0f)
                efficiency = 100.0f;
            gameWon = efficiency >= 90.0f;

            txtDialogTitle.setString(gameWon ? "VICTORY!" : "MISSION FAILED");
            txtDialogTitle.setFillColor(gameWon ? COLOR_UI_TEXT : sf::Color(200, 50, 50));
            sf::FloatRect tr = txtDialogTitle.getLocalBounds();
            txtDialogTitle.setOrigin(tr.width / 2, tr.height / 2);
            txtDialogTitle.setPosition(SCREEN_W / 2, boxY + 50);
            window->draw(txtDialogTitle);

            // stats logic
            std::stringstream ss;
            ss << "Traveled: " << (int)totalDistanceTraveled << " px\n\n";
            ss << "Optimal:  " << (int)optimalDistancePixels << " px\n\n";
            ss << "Rating:   " << std::fixed << std::setprecision(1) << efficiency << "%";

            txtDialogStats.setString(ss.str());
            sf::FloatRect sr = txtDialogStats.getLocalBounds();
            txtDialogStats.setOrigin(sr.width / 2, sr.height / 2);
            txtDialogStats.setPosition(SCREEN_W / 2, boxY + 160);
            window->draw(txtDialogStats);

            // draw btns
            btnDialogCross.draw(*window);
            btnDialogContinue.draw(*window);

            if (currentState == STATE_GAMEOVER)
            {
                btnDialogRetry.draw(*window);
            }
        }

        window->display();
    }

    bool run()
    {
        while (window->isOpen())
        {
            sf::Event e;
            while (window->pollEvent(e))
            {
                if (e.type == sf::Event::Closed)
                {
                    window->close();
                    return false;
                }
                if (e.type == sf::Event::KeyPressed && e.key.code == sf::Keyboard::F11)
                {
                    toggleFullscreen();
                }
                // On resize, re-apply view to keep letterbox behavior
                if (e.type == sf::Event::Resized)
                {
                    applyLetterboxView();
                }
            }
            update();
            render();
            if (continuePressed)
            {
                continuePressed = false;
                return gameWon;
            }
        }
        return false;
    }
};

int main()
{
    MazeLevel game;
    bool result = game.run();
    std::cout << "Game finished with result: " << (result ? "WIN" : "LOSE") << std::endl;
    return 0;
}

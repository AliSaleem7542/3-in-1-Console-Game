#include <iostream>
#include <windows.h>
#include <conio.h>
#include <ctime>
#include <fstream>
using namespace std;
// --------------------- Space Shooter Variables ---------------------
const int width = 30;
const int height = 20;
int playerX = width / 2, playerY = height - 2;
const int maxBullets = 5;
int bulletX[maxBullets], bulletY[maxBullets];
bool bulletActive[maxBullets] = {false};
int score = 0;
int highScore = 0; // From file
int playerHealth = 3;
int level = 1;
int enemySpeed = 1;
int numEnemies = 1;
const int maxEnemies = 6;
int enemyX[maxEnemies], enemyY[maxEnemies];
int enemyMoveCounter[maxEnemies] = {0};
bool bigEnemyActive = false;
int bigEnemyX, bigEnemyY;
int bigEnemyHealth = 6;
bool bigEnemyDirectionRight = true;
int bigEnemyMoveCounter = 0;
int bigEnemyBulletX, bigEnemyBulletY;
bool bigEnemyBulletActive = false;
int lastEnemyX[maxEnemies], lastEnemyY[maxEnemies];
int bulletMoveCounter = 0;
// --------------------- Dino Run Variables ---------------------
int dinoX, dinoY;
int dinoObstacleX;
int dinoObstacleSpeed = 1;
int dinoObstacleMoveCounter = 0;
bool isJumping = false;
int jumpCounter = 0;
int dinoScore = 0;
int dinoHighScore = 0;
// ----------------- Escape the Fire Maze Variables & Functions ------------------
const int mazeWidth = 20;
const int mazeHeight = 10;
char maze[mazeHeight][mazeWidth];
int mazeplayerX, mazeplayerY;
const int maxFires = 5;
int fireX[maxFires], fireY[maxFires];
int numFires = 1;
const int maxExits = 3;
int exitX[maxExits], exitY[maxExits];
int numExits = 1;
int fireSpreadTimer = 3;
int moveCounter = 0;
int fireSpreadCounter = 0;
int escapeHighScore = 9999;
//Functions
void gotoxy(int x, int y)
{
    COORD coord = {(SHORT)x, (SHORT)y};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}
void setColor(int color)
{
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}
void hideCursor()
{
    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100;
    info.bVisible = FALSE;
    SetConsoleCursorInfo(consoleHandle, &info);
}
//spaceshooter file handling
void loadSpaceHighScore()
{
    fstream file("Space_highscore.txt", ios::in); // Open for reading
    if (file.is_open())
    {
        file >> highScore;
        file.close();
    }
    else
    {
        highScore = 0; 
    }
}
void saveSpaceHighScore()
{
    if (score > highScore)
    {                                                  
        fstream file("Space_highscore.txt", ios::out); 
        if (file.is_open())
        {
            file << score;
            file.close();
        }
    }
}
//dino file handling
void loadDinoHighScore()
{
    fstream file("dino_highscore.txt", ios::in);
    if (file.is_open())
    {
        file >> dinoHighScore;
        file.close();
    }
    else
    {
        dinoHighScore = 0;
    }
}
void saveDinoHighScore()
{
    if (dinoScore > dinoHighScore)
    {
        fstream file("dino_highscore.txt", ios::out);
        if (file.is_open())
        {
            file << dinoScore;
            file.close();
        }
    }
}
//escape fire handling
void loadEscapeHighScore() {
    fstream file("fire_escape_highscore.txt", ios::in);
    if(file.is_open()) {
        file >> escapeHighScore;
        file.close();
    }
}
void saveEscapeHighScore(int moves) {
    if(moves < escapeHighScore) {
        fstream file("fire_escape_highscore.txt", ios::out);
        if(file.is_open()) {
            file << moves;
            file.close();
        }
    }
}
//space shooter game logic
void selectDifficulty()
{
    loadSpaceHighScore();
    int choice;
    cout << "Select Difficulty Level:\n";
    cout << "1. Easy (1 Enemy)\n";
    cout << "2. Medium (3 Enemies)\n";
    cout << "3. Hard (6 Enemies)\n";
    cout << "Previous High Score: " << highScore << endl;
    cout << "Enter choice: ";
    cin >> choice;
    if (choice == 1)
    {
        numEnemies = 1;
    }
    else if (choice == 2)
    {
        numEnemies = 3;
    }
    else if (choice == 3)
    {
        numEnemies = 6;
    }
    else
    {
        cout << "Invalid choice! Defaulting to Easy.\n";
        numEnemies = 1;
    }
}
void setup()
{
    srand(time(0)); // har dafa program start hone par new random numbers
    for (int i = 0; i < numEnemies; i++)
    {
        enemyX[i] = rand() % (width - 2) + 1; // rand hume random numbers deta hai
        enemyY[i] = 1;
    }
}
void drawspaceshooter()
{
    gotoxy(0, 0); // move cursor to top
    for (int y = 0; y < height; y++)
    {
    for (int x = 0; x < width; x++)
    {
      bool printed = false;
      if (y == 0 || y == height - 1 || x == 0 || x == width - 1)
 {
    setColor(9);
    cout << "#";
    setColor(9);
    printed = true;
}
    else if (x == playerX && y == playerY)
{
    setColor(10);
    cout << "A";
    setColor(7);
    printed = true;
}
    else
{
    for (int i = 0; i < maxBullets; i++)
 {
    if (bulletActive[i] && bulletX[i] == x && bulletY[i] == y)
    {
    setColor(6);
    cout << "|";
    setColor(7);
    printed = true;
    break;
    }
 }
    for (int i = 0; i < numEnemies; i++)
{
    if (enemyX[i] == x && enemyY[i] == y)
    {
    setColor(4);
    cout << "V";
    setColor(7);
    printed = true;
    break;
    }
}
    if (bigEnemyActive && bigEnemyX == x && bigEnemyY == y)
{
    setColor(5);
    cout << "B"; // BigEnemy
    setColor(7);
    printed = true;
}
        if (bigEnemyBulletActive && bigEnemyBulletX == x && bigEnemyBulletY == y)
{
    setColor(12);
    cout << "*"; // BigEnemy Bullet
        setColor(7);
    printed = true;
    }
}
    if (!printed)
    cout << " ";
    }
    cout << endl;
    }
    setColor(2);
    cout << "..............................." << endl;
    cout << "        >>> Health: " << playerHealth << endl;
    cout << "        >>> Score: " << score << endl;
    cout << "        >>> Level: " << level << endl;
    cout << "...............................";
    setColor(7);
}
void endScreen() {
    system("cls");
    cout << "====== GAME OVER ======" << endl;
    cout << "Your Final Score: " << score << endl;
    cout << "Press any key to return to the menu...";
    _getch();
}
void shoot()
{
    for (int i = 0; i < maxBullets; i++)
    {
    if (!bulletActive[i])
    {
    bulletActive[i] = true;
    bulletX[i] = playerX;
    bulletY[i] = playerY - 1;
     break;
    }
    }
}
void spaceinput()
{
    if (GetAsyncKeyState(VK_LEFT) & 0x8000) // 0*8000 hume btata hai ke key currently pressed hai ya nhi
    {
        if (playerX > 1)
            playerX--;
    }
    if (GetAsyncKeyState(VK_RIGHT) & 0x8000)
    {
        if (playerX < width - 2)
            playerX++;
    }
    if (GetAsyncKeyState(VK_UP) & 0x8000)
    {
        if (playerY > 1)
            playerY--;
    }
    if (GetAsyncKeyState(VK_DOWN) & 0x8000)
    {
        if (playerY < height - 2)
            playerY++;
    }
    if (GetAsyncKeyState(VK_SPACE) & 0x8000)
    {
        shoot();
    }
}
void spacelogic()
{
    bulletMoveCounter++;        // bullet speed
    if (bulletMoveCounter >= 2) // moves bullets every 2nd frame meaning slows bullet speed
    {
        bulletMoveCounter = 0;
        for (int i = 0; i < maxBullets; i++)
        {
            if (bulletActive[i])
            {
                bulletY[i]--;
                if (bulletY[i] < 1)
                {
                    bulletActive[i] = false; // Bullet gone off screen
                }
            }
        }
    }
    if (score != 0 && score % 100 == 0 && !bigEnemyActive)
    {
        bigEnemyActive = true;
        bigEnemyX = width / 2;
        bigEnemyY = 2;
        bigEnemyHealth = 6;
    }
    if (bigEnemyActive)
    {
        bigEnemyMoveCounter++;
        if (bigEnemyMoveCounter >= 5)
        { // Move slowly
            bigEnemyMoveCounter = 0;
            if (bigEnemyDirectionRight)
            {
                bigEnemyX++;
                if (bigEnemyX >= width - 2)
                    bigEnemyDirectionRight = false;
            }
            else
            {
                bigEnemyX--;
                if (bigEnemyX <= 1)
                    bigEnemyDirectionRight = true;
            }
        }
    }
    if (bigEnemyActive && !bigEnemyBulletActive)
    {
        bigEnemyBulletActive = true;
        bigEnemyBulletX = bigEnemyX;
        bigEnemyBulletY = bigEnemyY + 1;
    }
    if (bigEnemyBulletActive)
    {
        bigEnemyBulletY++;
        if (bigEnemyBulletY >= height - 1)
            bigEnemyBulletActive = false;
        // Bullet hits player
        if (bigEnemyBulletY == playerY && bigEnemyBulletX == playerX)
        {
            playerHealth--;
            bigEnemyBulletActive = false;
        }
    }
    for (int i = 0; i < numEnemies; i++)
    {
        enemyMoveCounter[i]++;
        if (enemyMoveCounter[i] >= (10 / enemySpeed))
        { // Move based on enemy speed
            enemyY[i]++;
            enemyMoveCounter[i] = 0;
        }
        if (enemyY[i] >= playerY && enemyX[i] == playerX) // when enemy collides with players
        {
            playerHealth--;
            enemyY[i] = 1;
            enemyX[i] = rand() % (width - 2) + 1;
        }
        if (enemyY[i] >= height - 1) // when enemy reaches bottom without hitting
        {
            enemyY[i] = 1;
            enemyX[i] = rand() % (width - 2) + 1;
        }
        for (int j = 0; j < maxBullets; j++)
        {
            if (bulletActive[j] && bulletX[j] == enemyX[i] && abs(bulletY[j] - enemyY[i]) <= 1) // collison with bullet
            {
                score += 10;             // score +10 on every collison
                bulletActive[j] = false; // Bullet disappears
                enemyY[i] = 1;
                enemyX[i] = rand() % (width - 2) + 1; // resets hit enemy on random number
                if (score % 50 == 0)
                {
                    level++;      // level increases with every 50 points
                    enemySpeed++; // Make enemies faster with each level
                }
            }
        }
        // Bullets hitting Big Enemy
        if (bigEnemyActive)
        {
            for (int i = 0; i < maxBullets; i++)
    {
        if (bulletActive[i] && bulletX[i] == bigEnemyX && abs(bulletY[i] - bigEnemyY) <= 1)
        {
            bigEnemyHealth--;
    bulletActive[i] = false;
            if (bigEnemyHealth <= 0)
            {
                bigEnemyActive = false;
                score += 50; // Bonus for destroying Big Enemy
        }
        }
      }
     }
    }
}
bool gameOver()
{
    return playerHealth <= 0;
}
//.........................escape fire game.................
void generateRandomMaze() {
    for(int y=0; y<mazeHeight; y++) {
        for(int x=0; x<mazeWidth; x++) {
            maze[y][x] = (rand()%5 == 0) ? '#' : ' '; // 20% walls
        }
    }
   // Place player
    playerX = 1; playerY = 1;
    maze[mazeplayerY][mazeplayerX] = 'P';
// Place exits
    for(int i=0;i<numExits;i++){
          do {
            exitX[i] = rand() % mazeWidth;
            exitY[i] = rand() % mazeHeight;
        } while(maze[exitY[i]][exitX[i]] != ' ');
        maze[exitY[i]][exitX[i]] = 'E';
    }
// Place fires
    for(int i=0;i<numFires;i++){
        do {
            fireX[i] = rand() % mazeWidth;
            fireY[i] = rand() % mazeHeight;
        } while(maze[fireY[i]][fireX[i]] != ' ');
        maze[fireY[i]][fireX[i]] = 'F';
    }
}
void drawMaze() {
    gotoxy(0, 0); // No flickering clear screen
// Top Border
    setColor(9);
    for (int x = 0; x < mazeWidth + 2; x++) cout << "#";
    cout << endl;
// Maze Rows with Left and Right Borders
    for (int y = 0; y < mazeHeight; y++) {
        setColor(9);
        cout << "#"; // Left border
        for (int x = 0; x < mazeWidth; x++) {
            if (x == mazeplayerX && y == mazeplayerY) {
                setColor(10); cout << 'P';
            }
            else if (maze[y][x] == '#') {
                setColor(9); cout << '#';
            }
            else if (maze[y][x] == 'F') {
                setColor(12); cout << 'F';
            }
            else if (maze[y][x] == 'E') {
                setColor(11); cout << 'E';
            }
            else {
                setColor(7); cout << ' ';
            }
        }
        setColor(9);
        cout << "#" << endl; // Right border
    }
    // Bottom Border
    setColor(9);
    for (int x = 0; x < mazeWidth + 2; x++) cout << "#";
    cout << endl;
    // Display Move Counter and High Score
    setColor(7);
    cout << "Moves: " << moveCounter << "  Best: " << escapeHighScore << endl;
}
void spreadFire() {
    for(int i=0;i<numFires;i++){
        int dir = rand()%4;
        int nx = fireX[i], ny = fireY[i];
        if(dir==0) ny--;
        else if(dir==1) ny++;
        else if(dir==2) nx--;
        else if(dir==3) nx++;

        if(nx>=0 && nx<mazeWidth && ny>=0 && ny<mazeHeight && maze[ny][nx]==' ') {
            maze[ny][nx] = 'F';
            fireX[i] = nx; fireY[i] = ny;
        }
    }
}
bool isExitReached() {
    for(int i=0;i<numExits;i++){
        if(mazeplayerX==exitX[i] && mazeplayerY==exitY[i]) return true;
    }
    return false;
}
bool isOnFire() {
    return maze[mazeplayerY][mazeplayerX]=='F';
}
void playEscapeFire() {
    loadEscapeHighScore();
    generateRandomMaze();
    moveCounter = 0;
    fireSpreadCounter = 0;

    while(true){
        drawMaze();
        
        if(isExitReached()){
            cout << "\nYou Escaped in " << moveCounter << " moves!\n";
            saveEscapeHighScore(moveCounter);
            system("pause");
            return;
        }

        if(isOnFire()){
            cout << "\nYou Burned! Game Over!\n";
            system("pause");
            return;
        }

        // --- Arrow key movement using GetAsyncKeyState ---
        int nx = mazeplayerX, ny = mazeplayerY;

        if (GetAsyncKeyState(VK_LEFT) & 0x8000) {
            nx--;
        } else if (GetAsyncKeyState(VK_RIGHT) & 0x8000) {
            nx++;
        } else if (GetAsyncKeyState(VK_UP) & 0x8000) {
            ny--;
        } else if (GetAsyncKeyState(VK_DOWN) & 0x8000) {
            ny++;
        }

        if ((nx != mazeplayerX || ny != mazeplayerY) && maze[ny][nx] != '#') {
            mazeplayerX = nx;
            mazeplayerY = ny;
            moveCounter++;
        }

        fireSpreadCounter++;
        if(fireSpreadCounter >= fireSpreadTimer){
            spreadFire();
            fireSpreadCounter = 0;
        }

        Sleep(100);
    }
}
void selectEscapeDifficulty() {
    int choice;
    cout<<"Select Escape Fire Maze Difficulty:\n1. Easy\n2. Medium\n3. Hard\nChoice: ";
    cin>>choice;
    if(choice==1){ numFires=1; numExits=3; fireSpreadTimer=4; }
    else if(choice==2){ numFires=2; numExits=2; fireSpreadTimer=3; }
    else { numFires=3; numExits=1; fireSpreadTimer=2; }
}
//........................Play dino run......................
void playDinoRun()
{
    dinoX = 5;
    dinoY = height - 2;
    dinoObstacleX = width - 2;
    dinoObstacleSpeed = 1;
    dinoObstacleMoveCounter = 0;
    isJumping = false;
    jumpCounter = 0;
    dinoScore = 0;
    loadDinoHighScore();

    while (true)
    {
        // Draw screen
        gotoxy(0, 0);
        for (int y = 0; y < height; y++)
        {
        for (int x = 0; x < width; x++)
    {
        bool printed = false;
    if (y == height - 1)
    { // Only bottom line (Ground)
        setColor(2);
    cout << "=";
       setColor(7);
    printed = true;
    }
    else if (x == dinoX && y == dinoY)
    { // Dino
        setColor(10);
    cout << "D";
       setColor(7);
    printed = true;
    }
        else if (x == dinoObstacleX && y == height - 2)
    { // Obstacle (Tree)
        setColor(12);
    cout << "T";
       setColor(7);
    printed = true;
}
    if (!printed)
        cout << " ";
    }
    cout << endl;
}
        // Display Score & High Score
    setColor(2);
    cout << "..............................." << endl;
    cout << "       >>> Score: " << dinoScore << endl;
    cout << "       >>> High Score: " << dinoHighScore << endl;
    cout << "..............................." << endl;
       setColor(7);
    // Input: Space to jump
    if (_kbhit())
        {
    char key = _getch();
    if (key == ' ')
    {
    if (!isJumping)
        {
        isJumping = true;
        jumpCounter = 4; // Now 4 frames jump instead of 3
    }
    }
    }
        // Jumping Logic
    if (isJumping)
        {
        dinoY = height - 3; // jump position
        jumpCounter--;
    if (jumpCounter <= 0)
        {
        isJumping = false;
        dinoY = height - 2; // back to ground
    }
    }
    // Obstacle Movement (speed controlled)
    dinoObstacleMoveCounter++;
    if (dinoObstacleMoveCounter >= (1 / dinoObstacleSpeed))
    { // Move obstacle smoothly
        dinoObstacleX--;
        dinoObstacleMoveCounter = 0;
    }
        // Reset Obstacle if reaches left wall
    if (dinoObstacleX <= 1)
    {
        dinoObstacleX = width - 2;
        dinoScore++;
    }
    // Speed increases after every 10 score
    if (dinoScore % 10 == 0 && dinoScore != 0)
    {
        dinoObstacleSpeed++;
    }
    // Collision Detection
    if (dinoObstacleX == dinoX && dinoY == height - 2)
    {
        setColor(4);
        gotoxy(width / 2 - 5, height / 2);
        cout << "GAME OVER!" << endl;
        gotoxy(width / 2 - 8, height / 2 + 1);
        cout << "Final Score: " << dinoScore << endl;
        setColor(7);
        saveDinoHighScore();
        system("pause");
        return; // return to main menu instead of exit
        }
       Sleep(80); // Adjust game speed here
    }
}
int main() {
    hideCursor();
    int choice;
    while(true) {
        system("cls");
        setColor(12);
        cout << "==== Ali's 3-in-1 Console Game ====" << endl;
        setColor(7);
        setColor(2);
        cout << "1. Space Shooter    "<<endl;
        cout << "2. Escape Fire Maze "<<endl;
        cout << "3. Dino Run         "<<endl;
        cout << "4. Exit             "<<endl;
        setColor(7);
        cout << "Enter your choice: ";
        cin >> choice;
        if(choice == 1) {
            selectDifficulty(); setup();
            while (!gameOver()) { drawspaceshooter(); spaceinput(); spacelogic(); Sleep(50); }
            endScreen();
        } else if(choice == 2) {
            selectEscapeDifficulty();
            playEscapeFire();
        } else if(choice == 3) {
            playDinoRun();
        } else if(choice == 4) {
            break;
        } else {
            cout << "Invalid Choice!";
            Sleep(1000);
        }
    }
    return 0;
}

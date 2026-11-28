//
//  main.cpp
//  Lumen
//
// 
//

#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <fstream>

const int rows = 6;
const int columns = 10;
const int cells = rows * columns;
const int start = 1*  columns + 1;
const int symbols = 1* columns +7;
const int note = 4 * columns + 2;
const int drawer = 4 * columns +7;
const int Exit = 1* columns +2;
const int infinity = 1000000;

class Map{
private:
    // * is wall
    // . is walkable floor
    char tiles[rows][columns + 1] = {
        "**********",
        "*.......**",
        "*...*....*",
        "**..*....*",
        "*....*...*",
        "**********"
    };
    std::vector<std::vector<int>>connections;
    
    int playerrow = 1;
    int playercolumn = 1;
    
    
    int getId(int row, int column) const {
        return row * columns + column;
    }
    
    void makinggraph(){
        connections.resize(cells);
        int rowchange[4] = {-1, 1, 0, 0};
        int columnchange[4] = {0, 0, -1, 1};
        
        for (int row = 0; row < rows; ++row) {
            for (int column = 0; column < columns; ++column) {
                if (!iswalkable(row, column)){
                    continue;
                }
                int current = getId(row, column);
                
                for (int direction = 0; direction < 4; ++direction) {
                    int nextrow = row + rowchange[direction];
                    int nextcolumn = column + columnchange[direction];
                    
                    if (iswalkable(nextrow, nextcolumn)){
                        int next = getId(nextrow, nextcolumn);
                        connections[current].push_back(next);
                    }
                }
            }
        }
    }
public:
    Map(){
        
        makinggraph();
    }
    bool iswalkable(int row, int column) const {
        if(row<0 || row>= rows){
            return false;
        }
        if (column <0 || column>= columns){
            return false;
        }
        return tiles[row][column] == '.';
    }
    
    int playerposition() const{
        return getId(playerrow, playercolumn);
    }
    
    bool moveplayer(const std::string& direction){
        int nextrow = playerrow;
        int nextcolumn = playercolumn;
        
        if (direction == "up"){
            --nextrow;
        }
        
        else if (direction == "down") {
            ++nextrow;
            
        }
        
        else if (direction == "left") {
            --nextcolumn;
        }
        
        else if (direction == "right") {
            ++nextcolumn;
            
        }
        
        else {
            return false;
        }
        
        if (!iswalkable(nextrow, nextcolumn)){
            return false;
        }
        
        int current = playerposition();
        int destination = getId(nextrow, nextcolumn);
        
        for (int next : connections[current]){
            if (next == destination){
                playerrow = nextrow;
                playercolumn = nextcolumn;
                return true;
            }
        }
        return false;
    }
    std::vector<int> BFS (int destination) const {
        std::vector<int>route;
        
        if (destination < 0 || destination>= cells){
            return route;
        }
        
        int destinationrow = destination/columns;
        int destinationcolumn = destination % columns;
        
        if (!iswalkable(destinationrow, destinationcolumn)){
            return route;
        }
        std::vector<int> distance(cells,infinity);
        std::vector<int> previous(cells, -1);
        
        std::queue<int>pending;
        
        int beginning = playerposition();
        
        distance[beginning] = 0;
        pending.push(beginning);
        
        while (!pending.empty()) {
            int current = pending.front();
            pending.pop();
            
            for (int next : connections [current]) {
                if (distance[next] == infinity) {
                    distance[next] = distance[current] +1;
                    previous[next] = current;
                    pending.push(next);
                }
            }
        }
        
        if (distance[destination] == infinity) {
            return route;
        }
        
        int current = destination;
        while (current != beginning) {
            route.push_back(current);
            current = previous[current];
        }
        
        route.push_back(beginning);
        
        std::vector<int> correctorder;
        
        for (int i = static_cast<int>(route.size()) - 1;
             i >= 0;
             --i){
            correctorder.push_back(route[i]);
        }
        
        return  correctorder;
    }
    
    void print(bool lampOn) const {
        std::cout << "\n";
        
        for (int row = 0; row < rows; ++row) {
            for (int column = 0; column < columns; ++column){
                int current = getId(row, column);
                
                if (current == playerposition()) {
                    std:: cout << '@';
                }
                
                else if (!lampOn){
                    std::cout << '?';
                }
                else if (current == symbols) {
                    std::cout << 'S';
                }
                else if (current == note){
                    std::cout << 'N';
                }
                else if (current == drawer){
                    std::cout << 'D';
                }
                else if (current == Exit) {
                    std::cout << 'E';
                }
                else {
                    std::cout << tiles[row][column];
                }
            }
            std::cout << '\n';
        }
        if (lampOn){
            std::cout << "\n@ player | S symbols | N note";
            std::cout << " | D drawer | E exit\n";
        }
    }
    bool isnear(int destination) const {
        int destinationrow = destination / columns;
        int destinationcolumn = destination % columns;
        int rowdistance = playerrow - destinationrow;
        int columndistance = playercolumn - destinationcolumn;
        
        if (rowdistance < 0) {
            rowdistance = -rowdistance;
        }
        
        if (columndistance < 0) {
            columndistance = -columndistance;
        }
        return rowdistance + columndistance <= 1;
    }
    
    bool saveimage(const std::string& message, bool lampOn) const {
        std::ofstream image("lumenmap.svg");
        
        if (!image) {
            return false;
        }
        
        const int tilesize = 60;
        
        int width = columns * tilesize;
        int mapheight = rows * tilesize;
        std::vector<std::string> lines;
        std::string line;
        
        for (char character : message){
            if (character == '\n') {
                lines.push_back(line);
                line.clear();
            }
            else if (character == ' ' && line.size() >= 55){
                lines.push_back(line);
                line.clear();
            }
            else {
                line += character;
            }
        }
        lines.push_back(line);
        
        int panelheight = 90 + static_cast<int>(lines.size()*24);
        int height = mapheight + panelheight;
        
        image << "<svg xmlns=\"http://www.w3.org/2000/svg\" "
        << "width=\"" << width << "\" "
        << "height=\"" << height << "\" "
        << "viewBox=\"0 0 " << width << " " << height << "\">\n";
        
        image << "<rect width=\"100%\" height=\"100%\" "
        << "fill=\"#101923\"/>\n";
        
        for (int row = 0; row < rows; ++row) {
            for (int column = 0; column < columns; ++column) {
                std::string color;
                
                if (!lampOn) {
                    color = "#172331";
                }
                else if (iswalkable(row, column)) {
                    color = "#314f69";
                }
                else {
                    color = "#8497ad";
                }
                
                image << "<rect x=\"" << column * tilesize
                << "\" y=\"" << row * tilesize
                << "\" width=\"" << tilesize - 1
                << "\" height=\"" << tilesize - 1
                << "\" fill=\"" << color << "\"/>\n";
                
                if (lampOn) {
                    int current = getId(row, column);
                    std::string label;
                    
                    if (current == symbols) {
                        label = "S";
                    }
                    else if (current == note) {
                        label = "N";
                    }
                    else if (current == drawer) {
                        label = "D";
                    }
                    else if (current == Exit) {
                        label = "E";
                    }
                    
                    if (!label.empty()) {
                        image << "<text x=\"" << column * tilesize + 20
                        << "\" y=\"" << row * tilesize + 40
                        << "\" fill=\"white\" "
                        << "font-family=\"sans-serif\" "
                        << "font-size=\"24\">"
                        << label << "</text>\n";
                    }
                }
            }
        }
        
        int playerx = playercolumn * tilesize + tilesize / 2;
        int playery = playerrow * tilesize + tilesize / 2;
        
        image << "<circle cx=\"" << playerx
        << "\" cy=\"" << playery
        << "\" r=\"15\" fill=\"#f7f7f7\"/>\n";
        
        image << "<rect x=\"0\" y=\"" << mapheight
        << "\" width=\"" << width
        << "\" height=\"" << panelheight
        << "\" fill=\"#172331\"/>\n";
        
        int texty = mapheight + 75;
        
        for(const std::string& textline:lines) {
            image << "<text x=\"25\" y=\"" << texty
            << "\" fill=\"white\" "
            << "font-family=\"sans-serif\" " << "font-size=\'13'>"
            << textline << "</text>\n";
            texty += 24;
        }
        
        image << "</svg>\n";
        image.close();
        
        return !image.fail();
    }
};

class puzzlegraph {
private:
    std::vector<std::string>puzzles;
    std::vector<std::vector<int>>connections;
    
    bool isValidpuzzel (int id) const{
        return id >= 0 &&
        static_cast<std::size_t>(id) < puzzles.size();
        
    }
    
public:
    int addpuzzle (const std::string& name) {
        puzzles.push_back(name);
        connections.emplace_back();
        return static_cast<int>(puzzles.size()) - 1;
    }
    void addconnections(int from,int to) {
        if (!isValidpuzzel(from) || !isValidpuzzel(to)) {
            std::cout << "Error: Invalid puzzle ID.\n";
            return;
        }
        
        connections[from].push_back(to);
        
    }
    void print() const {
        for (std::size_t i = 0; i< puzzles.size(); ++i) {
            std::cout << puzzles[i] << " leads to: ";
            
            if(connections[i].empty()) {
                std::cout << "no next puzzle";
            }
            for (int next : connections[i]) {
                std::cout<< puzzles[next] << " ";
            }
            std::cout<< '\n';
        }
    }
    
    void BFS (int start) const {
        if(!isValidpuzzel(start)) {
            std::cout << "invalid starting puzzle.\n";
            return;
        }
        
        std::vector<bool> visited (puzzles.size(), false);
        std::queue<int> pending;
        
        visited[start] = true;
        pending.push(start);
        
        while(!pending.empty()) {
            int current = pending.front();
            pending.pop();
            
            std::cout<< puzzles[current]<< '\n';
            
            for (int next : connections[current]){
                if(!visited.at(next)){
                    visited[next] = true;
                    pending.push(next);
                }
            }
        }
    }
};


class Game {
private:
    
    Map map;

    bool lampFound = false;
    bool lampOn = false;
    bool symbolsfound = false;
    bool notefound = false;
    bool draweropen = false;
    bool keyfound = false;
    bool escaped = false;
    
    std::string message = "You wake up on a cold floor. Everything is dark. Find a lamp.";
    
    void updatemap() const {
        
        if (!map.saveimage(message, lampOn)) {
            std::cerr << "Cannot save lumenmap.svg.\n";
        }
    }
    
    void showMenu() const {
        std::cout << "\nWhat will you do??\n";
        std::cout << "1. Look around\n";
        std::cout << "2. Search nearby\n";
        std::cout << "3. Switch on the light\n";
        std::cout << "5. Quit\n";
        std::cout << "6. Enter drawer code\n";
        std::cout << "7. Take the key\n";
        std::cout << "8. Open the exit\n";
        std::cout << "9. Read your notes\n";
        std::cout << "10. Get a direction hint\n";
        std::cout << "\n Type up, down, left, right to move.\n";
        std::cout << "Press enter to repeat your last direction.\n";
        std::cout << "> " ;
    }
    void lookAround() {
        if (!lampOn) {
            message =
            "It is too dark. You hear water dripping nearby.";
            return;
        }
            
            
            if (map.isnear(symbols)){
                symbolsfound = true;
                
                message =
                "Symbols: Elephant, Horse, Saint Mary. "
                "Remember the order.";
            }
            else if(map.isnear(note)) {
                notefound = true;
                
            message =
            "You found an old and torn note.\n\n"
                "The Three Guardians\n\n"
                "The first one carries memories that never fade.\n"
                "The second one runs where freedom awaits.\n"
                "The third one watches over theose who have have lost their way.\n\n"
                "Within their names, three numbers sleep.\n"
                "Count what is written, not the silence between.\n"
                "What the guardians conceal, the lock remembers.";
        }
            else if (map.isnear(drawer)){
                if (!draweropen) {
                    message = "A three digit lock keeps the drawer closed.";
                }
                else if (!keyfound) {
                    message = "A key lies instde the drawer. Pick 7 to take it.";
                }
                else{
                    message = "The drawer is empty.";
                }
            }
            else if (map.isnear(Exit)) {
                message = "There is a locked door. It needs a key.";
            }
            else {
                message = "You see walls and open road. Explore the marked places.";
            }
    }
        void searchNearby() {
        if (!lampFound) {
            lampFound = true;
            
           message = "You carefully feel along the floor. Your hand touches a lamp. You pick it up and find its switch.";
        } else {
            message = "You search within reach, Look at objects to find clues.";
        }
    }
    void switchoLight(){
        if (!lampFound){
            message = "You need to find a lamp first.";
        } else if (!lampOn) {
            lampOn = true;
            
            message = "The lamp is on. You can explore";
        } else {
            message = "The lamp is already on.";
        }
    }
    void walkForward() {
        if (!lampOn) {
            message = "It is too dark to walk. You need to find and switch on a light.";
            return;
        }
            std::cout << "\nWhich direction do you want to go? Enter up, down, left, right:\n> "
        << "\nPress enter to repeat your last move.\n> ";
        
        std::string direction;
        
        if (!std::getline(std::cin, direction)) {
            return;
        }
        if (direction.empty()){
            direction = lastdirection;
        }
        if (direction.empty()) {
            message = "Choose a direction." ;
            return;
        }
        if (direction !="up" && direction != "down" && direction != "left" && direction != "right") {
            message = "Unknown direction. Enter up, down, left or right." ;
            return;
        }
        lastdirection = direction;
        
        if (map.moveplayer(direction)) {
            message = "You move " + direction + ", carrying the lamp.";
        } else {
            message = "A wall blocks your way.";
        }
    }
        void openDrawer() {
            if (!lampOn) {
                message = "Switch on the lamp first.";
                return;
            }
            
            if (draweropen) {
                
                message = "The drawer is already open.";
                return;
            }
            
            if (!symbolsfound || !notefound) {
                message = "Find and investigate both the symbols and the note first.";
                return;
            }
            
            std::cout << "\nEnter the three digit code:\n>";
            
            std::string answer;
            
            if (!std::getline(std::cin, answer)) {
                return;
            }
            
            if (answer == "859") {
                draweropen = true;
                message = "You hear the lock clicks. The drawer opens, and a key is inside";
            }
            else {
                message = "The lock still is closed. Read again the note and try again.";
            }
        }
        void takekey(){
            if (!lampOn) {
                message = "Switch on the lamp first.";
            }
            else if (map.playerposition() !=drawer) {
                message = " Go to the drawer first.";
                return;
            }
            else if (!draweropen) {
                message = "Still locked.";
            }
            else if (keyfound) {
                message = "You already have the ket.";
            }
            else {
                keyfound = true;
                message = "You took the key. Return to the exit.";
            }
        }
        void openExit(){
            if(map.playerposition() !=Exit) {
                message = "Go to the exit first.";
            }
            else if (!keyfound) {
                message = "The door is locked, you should find the key.";
            }
            else {
                escaped = true;
                message = "The door opens. You escaped from Lumen!";
            }
        }
        
        void readnotes(){
            if (!symbolsfound && !notefound){
                message = "You have not collected any clues yet.";
                return;
            }
            std::cout << "\nYour collected clues:\n";
            if (symbolsfound){
                std::cout << "Elephant, Horse, Saint Mary.\n";
            }
            if (notefound){
                std::cout << "You found an old and torn note.\n\n"
                "The Three Guardians\n\n"
                "The first one carries memories that never fade.\n"
                "The second one runs where freedom awaits.\n"
                "The third one watches over theose who have have lost their way.\n\n"
                "Within their names, three numbers sleep.\n"
                "Count what is written, not the silence between.\n"
                "What the guardians conceal, the lock remembers.";
            }
            message = "Your collected clues are shown in the terminal.";
        }
        
        void showhint(){
            if (!lampOn){
                message = "Find the lamp first and switch on.";
                return;
            }
            int destination;
            
            if(!symbolsfound){
                destination = symbols;
            }
            else if (!notefound) {
                destination = note;
            }
            else if (!keyfound) {
                destination = drawer;
            }
            else {
                destination = Exit;
            }
            
            std::vector<int> route = map.BFS(destination);
            
            if(route.empty()) {
                message = "No route was found.";
                return;
            }
            if(map.isnear(destination)) {
                if (destination == drawer) {
                    if (!draweropen) {
                        message = "You are at the drawer. Pick 6 to enter the code.";
                    }
                    else {
                        message = "Pick 7 to take the key";
                    }
                }
                else if (destination == Exit) {
                    message = "Pick 8 to exit.";
                }
                else{
                    message = "Pick 1 to reveal the clue here.";
                }
                return;
            }
            int current = route[0];
            int next = route[1];
            
            std::string direction;
            
            if (next == current - columns) {
                direction = "up";
            }
            else if (next == current + columns) {
                direction = "down";
            }
            else if (next == current - 1) {
                direction = "left";
            }
            else {
                direction = "right";
            }
            
            int steps = static_cast<int>(route.size()) - 1;
            
            std::cout << "\nBFS shortest"<< steps << "steps.\n";
            message = "move " + direction + " toward your next objective. " + std::to_string(steps) + "steps to its tile";
        }
    std::string lastdirection;

    
public:
    void run() {
        std::cout << "L U M E N\n\n"
        << "Find the light. Solve the riddle and escape.\n";
        
        updatemap();
        std::string choice;
        
        while (!escaped) {
            showMenu();
            
            if (!std::getline(std::cin, choice)) {
                return;
            }
            if(choice.empty() ||
                choice == "up" ||
                choice == "down" ||
                choice == "left" ||
               choice == "right") {
                
                if (!lampOn) {
                    message = "Switch on the lamp first.";
                }
                else{
                    if(!choice.empty()) {
                        lastdirection = choice;
                    }
                    if (lastdirection.empty()) {
                        message = "Choose a direction: up down left right";
                    }
                    else if (map.moveplayer(lastdirection)) {
                        message = "You move " + lastdirection + ".";
                    }
                    else {
                        message = "A wall is blocking your way.";
                    }
                }
            }
                
            if (choice == "1") {
                lookAround();
            }
            else if (choice == "2") {
                searchNearby();
            }
            else if (choice == "3") {
                switchoLight();
            }
            else if (choice == "5") {
                message = "Closing Lumen.";
                updatemap();
                return;
                
            } else if (choice == "6") {
                openDrawer();
            }
            else if (choice == "7") {
                takekey();
            }
            else if (choice == "8") {
                openExit();
            }
            else if (choice == "9") {
                readnotes();
            }
            else if (choice == "10") {
                showhint();
            }
            
            else {
                message = "Enter 1 to 10, a direction, or press enter to move again";
            }
            updatemap();
        }
        std::cout << "\nThank you for playing Lumen!\n";
        
    }
};

    int main(){
        puzzlegraph room;
        int lamp = room.addpuzzle("turn on lamp");
        int symbol = room.addpuzzle("discover wall symbol");
        int drawer = room.addpuzzle("open drawer");
        int key = room.addpuzzle("collect keys");
        int exit = room.addpuzzle("unlock exit");
        
        room.addconnections(lamp,symbol);
        room.addconnections(symbol, drawer);
        room.addconnections(drawer, key);
        room.addconnections(key, exit);
        
        std::cout<< "Lumen puzzle graph:\n";
        room.print();
        
        std::cout << "\nBFS traversal from the lamp:\n";
        room.BFS(lamp);
        
        std::ofstream preview("lumenpreview.html");
        
        if(!preview) {
            std::cerr << "Cannot create lumenpreview.html.\n";
            return 1;
        }
        
        preview << R"HTML(
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
<meta http-equiv="refresh" content ="1">
    <meta name="viewport" content = "width = device-width, initial-scale=1">
    <title> Lumen </title>
    
    <style>
body{ margin: 0;
padding: 20px;
background: #101923;
color: white;
font-family: sans-serif;
}
img{
display: block;
width: 100%;
max-width: 1320px;
height:auto;
margin: auto;
}
p {
text-align: center;
}

</style>
</head>
<body>
<img src="lumenmap.svg" alt="Lumen map and story">
<p> Choose an action in the console, the result will show here.</p>
</body>
</html>
)HTML" ;
        
        preview.close();
        if (!preview) {
            std::cerr << "Cannot finish saving lumenpreview.html.\n";
            return 1;
        }
        std::cout << "\nOpen lumenpreview.html for updates.\n";
        Game game;
        game.run();
        
        return 0;
};

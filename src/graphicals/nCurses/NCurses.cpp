/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** NCurses
*/

#include "graphicals/nCurses/NCurses.hpp"

const std::unordered_map<int, arcade::Event::Type> arcade::NCurses::eventMap = {
    {'a', arcade::Event::Type::A},
    {'b', arcade::Event::Type::B},
    {'c', arcade::Event::Type::C},
    {'d', arcade::Event::Type::D},
    {'e', arcade::Event::Type::E},
    {'f', arcade::Event::Type::F},
    {'g', arcade::Event::Type::G},
    {'h', arcade::Event::Type::H},
    {'i', arcade::Event::Type::I},
    {'j', arcade::Event::Type::J},
    {'k', arcade::Event::Type::K},
    {'l', arcade::Event::Type::L},
    {'m', arcade::Event::Type::M},
    {'n', arcade::Event::Type::N},
    {'o', arcade::Event::Type::O},
    {'p', arcade::Event::Type::P},
    {'q', arcade::Event::Type::Q},
    {'r', arcade::Event::Type::R},
    {'s', arcade::Event::Type::S},
    {'t', arcade::Event::Type::T},
    {'u', arcade::Event::Type::U},
    {'v', arcade::Event::Type::V},
    {'w', arcade::Event::Type::W},
    {'x', arcade::Event::Type::X},
    {'y', arcade::Event::Type::Y},
    {'z', arcade::Event::Type::Z},
    {KEY_UP, arcade::Event::Type::UP},
    {KEY_DOWN, arcade::Event::Type::DOWN},
    {KEY_LEFT, arcade::Event::Type::LEFT},
    {KEY_RIGHT, arcade::Event::Type::RIGHT},
    {KEY_PPAGE, arcade::Event::Type::PAGE_UP},
    {KEY_NPAGE, arcade::Event::Type::PAGE_DOWN},
    {KEY_DC, arcade::Event::Type::DEL},
    {KEY_F(1), arcade::Event::Type::F1},
    {KEY_F(2), arcade::Event::Type::F2},
    {KEY_F(3), arcade::Event::Type::F3},
    {KEY_F(4), arcade::Event::Type::F4},
    {KEY_F(5), arcade::Event::Type::F5},
    {KEY_F(6), arcade::Event::Type::F6},
    {KEY_F(7), arcade::Event::Type::F7},
    {KEY_F(8), arcade::Event::Type::F8},
    {KEY_F(9), arcade::Event::Type::F9},
    {KEY_F(10), arcade::Event::Type::F10},
    {KEY_F(11), arcade::Event::Type::F11},
    {KEY_F(12), arcade::Event::Type::F12},
    {10, arcade::Event::Type::ENTER},
    {27, arcade::Event::Type::ESCAPE},
    {'\t', arcade::Event::Type::TAB}
};

arcade::NCurses::NCurses() :
_window(initscr()),
_startPos(0, 0),
_mapPos(0, 0),
_textsN(0)
{
    cbreak();
    noecho();
    curs_set(0);
    nodelay(this->_window, TRUE);
    keypad(this->_window, TRUE);
    mousemask(BUTTON1_CLICKED | BUTTON3_CLICKED, NULL);
}

arcade::NCurses::~NCurses()
{
    std::cout << "Ncurses destroy" << std::endl;
    endwin();
}

void arcade::NCurses::display(arcade::Data &data)
{
    size_t termX;
    size_t termY;

    if (data.getGameMap().empty()) {
        this->_matrixWidth = 0;
        this->_matrixHeight = 0;
    } else {
        this->_matrixWidth = data.getGameMap()[0].size();
        this->_matrixHeight = data.getGameMap().size();
    }
    clear();
    getmaxyx(this->_window, termX, termY);
    if (data.getGameMap().size() > 0 &&
        (termX < this->_matrixHeight + 2 || termY < this->_matrixWidth + this->_textsN)) {
        printw("Window too small!");
    } else {
        this->displayTexts(data.getTexts());
        if (data.getGameMap().size() != 0)
            this->drawMap(data);
    }
    refresh();
}

void arcade::NCurses::drawMap(arcade::Data &data)
{
    int line = this->_startPos.second + this->_textsN;

    move(line, this->_startPos.first);
    drawLine(data.getGameMap()[0].size() + 2);
    line++;
    this->_mapPos.first = this->_startPos.first + 1;
    this->_mapPos.second = line;
    for (std::vector vect : data.getGameMap()) {
        move(line, this->_startPos.first);
        printw("|");
        for (int label : vect) {
            this->display_char(label, data.getMapReferences());
        }
        printw("|");
        line++;
    }
    move(line, this->_startPos.first);
    drawLine(data.getGameMap()[0].size() + 2);
}

void arcade::NCurses::displayTexts(std::vector<arcade::Text> &texts)
{
    this->_textsN = 0;
    for (Text &text : texts) {
        printw("%s\n", text.getContent().c_str());
        move(this->_startPos.second + this->_textsN, this->_startPos.first);
        this->_textsN++;
    }
}

void arcade::NCurses::display_char(int label, std::map<int, std::pair<std::string, char>> mapRefs) const
{
    if (mapRefs.find(label) == mapRefs.end()) {
        printw("%d ", label);
    } else {
        printw("%c ", mapRefs[label].second);
    }
}

void arcade::NCurses::drawLine(int length) const
{
    for (int i = 0; i < length; i++)
        if (i == 0 || i == length - 1)
            printw("+");
        else
            printw("==");
}

void arcade::NCurses::manageMouseEvents(std::queue<arcade::Event> &eventQueue)
{
    MEVENT mEvent;
    std::pair<int, int> pos;

    if (getmouse(&mEvent) == OK)
        {
            pos = this->getTilePosFromMouseClick(mEvent.x, mEvent.y);
            if(mEvent.bstate & BUTTON1_CLICKED)
                eventQueue.push(arcade::Event(arcade::Event::Type::MOUSE_LEFT_CLICK, pos.first, pos.second));
            else if(mEvent.bstate & BUTTON3_CLICKED)
                eventQueue.push(arcade::Event(arcade::Event::Type::MOUSE_RIGHT_CLICK, pos.first, pos.second));
        }
}

std::pair<int, int> arcade::NCurses::getTilePosFromMouseClick(const int mouseX, const int mouseY)
{
    int tileX = (mouseX - this->_mapPos.first) / 2;
    int tileY = mouseY - this->_mapPos.second;

    // check if the output tile coords is in range
    if (tileX < 0 || tileX >= static_cast<int>(this->_matrixWidth) || tileY < 0 || tileY >= static_cast<int>(this->_matrixHeight))
        return std::pair<int, int>(-1, -1);
    return std::pair<int, int>(tileX, tileY);
}

void arcade::NCurses::catchEvent(std::queue<arcade::Event> &eventQueue)
{
    int event = wgetch(this->_window);

    if (event == KEY_MOUSE)
        this->manageMouseEvents(eventQueue);
    else {
        if (this->eventMap.find(event) != this->eventMap.end())
            eventQueue.push(arcade::Event(this->eventMap.at(event)));
    }
}

extern "C"
{
    bool *isGame()
    {
        return new bool(false);
    }

    arcade::IGraphical *getLibEntryPoint()
    {
        return new arcade::NCurses;
    }
}

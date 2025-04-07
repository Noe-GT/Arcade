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
    {KEY_ENTER, arcade::Event::Type::ENTER}
};

arcade::NCurses::NCurses() :
_window(initscr()),
_startx(0),
_starty(0),
_textsN(0)
{
    noecho();
    nodelay(this->_window, TRUE);
    keypad(this->_window, TRUE);
    curs_set(0);
}

arcade::NCurses::~NCurses()
{
    std::cout << "Ncurses destroy" << std::endl;
    endwin();
}

void arcade::NCurses::drawGame(arcade::Data &data)
{
    int line = this->_starty;

    this->_textsN = 0;
    this->displayTexts(data.getTexts(), line);
    move(line, this->_startx);
    drawLine(this->_matrixWidth + 2);
    line++;
    for (std::vector vect : data.getGameMap()) {
        move(line, this->_startx);
        printw("|");
        for (int label : vect) {
            this->display_char(label, data.getMapReferences());
        }
        printw("|");
        line++;
    }
    move(line, this->_startx);
    drawLine(this->_matrixWidth + 2);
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
    if (termX < this->_matrixHeight + 2 || termY < this->_matrixWidth + this->_textsN) {
        printw("Window too small!");
    } else
        this->drawGame(data);
    refresh();
}

void arcade::NCurses::displayTexts(std::vector<arcade::Text> &texts, int &line)
{
    for (Text &text : texts) {
        printw("%s\n", text.getContent().c_str());
        move(line, this->_startx);
        this->_textsN++;
        line++;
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

    if (getmouse(&mEvent) == OK)
        {
            if(mEvent.bstate & BUTTON1_PRESSED)
            {
                eventQueue.push(arcade::Event(arcade::Event::Type::MOUSE_RIGHT_CLICK));
            }
            else if(mEvent.bstate & BUTTON2_PRESSED)
            {
                eventQueue.push(arcade::Event(arcade::Event::Type::MOUSE_LEFT_CLICK));
            }
        }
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

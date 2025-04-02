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
    {KEY_DL, arcade::Event::Type::DEL},
    {666666666, arcade::Event::Type::ESCAPE},
    {KEY_ENTER, arcade::Event::Type::ENTER},
    {KEY_F0, arcade::Event::Type::SPACE}
};

arcade::NCurses::NCurses() :
_window(initscr()),
_startx(0),
_starty(0)
{
    this->setMetadata();
    noecho();
    nodelay(this->_window, TRUE);
    keypad(this->_window, TRUE);
    curs_set(0);
}

arcade::NCurses::~NCurses()
{
    endwin();
}

void arcade::NCurses::drawGame(arcade::Data &data)
{
    int line = this->_starty + 1;

    this->displayTexts(data.getTexts());
    move(line, this->_startx);
    drawLine(data.getGameMap()[0].size() + 2);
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
    drawLine(data.getGameMap()[0].size() + 2);
}

void arcade::NCurses::display(arcade::Data &data)
{
    size_t termX;
    size_t termY;

    clear();
    getmaxyx(this->_window, termX, termY);
    if (termX < (data.getGameMap().size()) + 2 || termY < data.getGameMap()[0].size() + 3) {
        printw("Window too small!");
    } else
        this->drawGame(data);
    refresh();
}

void arcade::NCurses::displayTexts(std::vector<arcade::Text> &texts) const
{
    for (Text &text : texts)
        printw("%s ", text.getContent().c_str());
}

void arcade::NCurses::display_char(int label, std::map<int, std::pair<std::string, char>> mapRefs)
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

std::unique_ptr<arcade::metadata::metadata_t> &arcade::NCurses::getMetadata()
{
    return this->_metadata;
}

void arcade::NCurses::setMetadata()
{
    this->_metadata = std::make_unique<metadata::metadata_t>();
    this->_metadata->libName = "arcade_ncurses.so";
    this->_metadata->name = "NCurses";
    this->_metadata->type = arcade::metadata::GRAPHICAL;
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
    arcade::metadata::metadata_t *getLibMetadata()
    {
        arcade::NCurses tmp;

        return new arcade::metadata::metadata_t(*tmp.getMetadata());
    }

    arcade::IGraphical *getLibEntryPoint()
    {
        return new arcade::NCurses;
    }
}

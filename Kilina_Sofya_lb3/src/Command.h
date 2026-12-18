#pragma once
enum class CommandType
{
    MOVE_UP, MOVE_DOWN, MOVE_LEFT, MOVE_RIGHT,
    USE_ABILITY,
    END_TURN,
    SAVE,
    LOAD,
    RESTART,
    MENU,
    QUIT,
    CHOOSE_ABILITY,
    IMPROVE_ABILITY,
    NONE
};
struct Command
{
    CommandType type=CommandType::NONE;
    int index=-1;   
    int tx=-1;      
    int ty=-1; 
};
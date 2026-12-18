#include <cstdlib>
#include <ctime>
#include <iostream>
#include "Game.h"
#include "LevelGenerator.h"
#include "ReadingFromConsole.h"
#include "SaveManager.h"
#include "Logger.h"

template <class LevelGen, class LoggerT>
Command askRankChoice(Game<LevelGen, LoggerT>& game, std::istream& in)
{
    const Robot& player = game.getPlayer();
    std::cout << "\n NEW RANK " << std::endl;

    Command cmd;

    if (player.canLearnNewAbility())
    {
        std::cout << "1 - learn new ability" << std::endl;
        std::cout << "2 - improve existing" << std::endl;
        std::cout << "Choice: ";
        int mode;
        in >> mode;

        if (mode == 1)
        {
            std::vector<int> avail = game.getAvailableAbilityTypes();
            for (size_t i = 0; i < avail.size(); i++)
            {
                std::unique_ptr<Ability> ab = createAbilityByType(avail[i]);
                std::cout << (i + 1) << " - " << ab->getName()
                          << " (energy: " << ab->getEnergyCost() << ")" << std::endl;
            }
            std::cout << "Choice: ";
            int n;
            in >> n;
            if (n >= 1 && n <= (int)avail.size())
            {
                cmd.type = CommandType::CHOOSE_ABILITY;
                cmd.index = avail[n - 1];
            }
            return cmd;
        }
    }

    std::cout << "Which ability to improve?" << std::endl;
    for (int i = 0; i < player.getAbilityCount(); i++)
        std::cout << (i + 1) << " - " << player.getAbility(i).getName() << std::endl;
    std::cout << "Choice: ";
    int n;
    in >> n;
    if (n >= 1 && n <= player.getAbilityCount())
    {
        cmd.type = CommandType::IMPROVE_ABILITY;
        cmd.index = n - 1;
    }
    return cmd;
}

template <class LevelGen, class LoggerT>
void runGameLoop(Game<LevelGen, LoggerT>& game, Reading& reader,
                 Renderer& renderer, std::istream& in, LoggerT& logger)
{
    while (true)
    {
        GameState state = game.getState();

        if (state == GameState::WIN)
        {
            std::cout << "\n YOU WIN " << std::endl;
            return;
        }
        if (state == GameState::LOSE)
        {
            std::cout << "\n GAME OVER " << std::endl;
            return;
        }
        if (state == GameState::QUIT)
        {
            std::cout << "\n QUIT " << std::endl;
            return;
        }

        std::cout << "\n - Level " << game.getLevelNumber() << " - " << std::endl;
        renderer.draw(game.getField(), game.getPlayer(),
                      game.getEnemies(), game.getFactory());

        if (state == GameState::WAITING_RANK_CHOICE)
        {
            Command cmd = askRankChoice(game, in);
            game.processCommand(cmd);
            continue;
        }

        Command cmd = reader.getCommand();

        if (cmd.type == CommandType::SAVE)
        {
            logger.programInfo("Attempt to save game");
            SaveData data = game.makeSaveData();
            if (SaveManager::save(data, "save.txt"))
            {
                std::cout << "Game saved" << std::endl;
                logger.programInfo("Game saved successfully");
            }
            else
            {
                std::cout << "Save failed" << std::endl;
                logger.programError("Save failed: cannot write file");
            }
            continue;
        }

        if (cmd.type == CommandType::LOAD)
        {
            logger.programInfo("Attempt to load game");
            SaveData data;
            if (!SaveManager::load("save.txt", data))
            {
                std::cout << "Load failed" << std::endl;
                logger.programError("Load failed: file missing or invalid");
                continue;
            }
            if (!game.loadFrom(data))
            {
                std::cout << "Load failed" << std::endl;
                logger.programError("Load failed: loadFrom returned false");
                continue;
            }
            std::cout << "Loaded" << std::endl;
            logger.programInfo("Game loaded successfully");
            continue;
        }
        game.processCommand(cmd);
    }
}

template <class LevelGen>
void runGameWithLogger(LevelGen gen, int ab, bool split, unsigned mask,
                       Reading& reader, Renderer& renderer)
{
    if (split)
    {
        SplitFileLogger logger;
        logger.setEnabled(mask);
        Game<LevelGen, SplitFileLogger> game(gen, logger);
        game.startNewGame(ab);
        runGameLoop(game, reader, renderer, std::cin, logger);
    }
    else
    {
        SingleFileLogger logger;
        logger.setEnabled(mask);
        Game<LevelGen, SingleFileLogger> game(gen, logger);
        game.startNewGame(ab);
        runGameLoop(game, reader, renderer, std::cin, logger);
    }
}

template <class LevelGen>
void runLoadWithLogger(LevelGen gen, const SaveData& data,
                       Reading& reader, Renderer& renderer)
{
    SingleFileLogger logger;
    logger.setEnabled(0);
    Game<LevelGen, SingleFileLogger> game(gen, logger);
    if (!game.loadFrom(data))
    {
        std::cout << "Load failed" << std::endl;
        return;
    }
    runGameLoop(game, reader, renderer, std::cin, logger);
}

int main()
{
    std::srand((unsigned)std::time(nullptr));
    KeysConfig keys;
    keys.loadFromFile("keys.txt");
    ReadingFromConsole reader(keys, std::cin);
    Renderer renderer;

    std::cout << "Log mask, 4 flags (progInfo gameInfo progErr gameErr), 0/1: ";
    int a, b, c, d;
    std::cin >> a >> b >> c >> d;
    unsigned mask = (unsigned)((a ? LoggerBase::CH_PROG_INFO : 0) |
                               (b ? LoggerBase::CH_GAME_INFO : 0) |
                               (c ? LoggerBase::CH_PROG_ERR : 0) |
                               (d ? LoggerBase::CH_GAME_ERR : 0));

    std::cout << "Log files: 1-one file, 2-split: ";
    int splitChoice;
    std::cin >> splitChoice;
    bool split = (splitChoice==2);

    bool quit = false;
    while (!quit)
    {
        std::cout << "\n MENU " << std::endl;
        std::cout << "1 - new game" << std::endl;
        std::cout << "2 - load game" << std::endl;
        std::cout << "3 - quit" << std::endl;
        std::cout << "Choice: ";
        int choice;
        std::cin >> choice;

        if (choice == 3)
        {
            quit = true;
            continue;
        }
        if (choice == 2)
        {
            SaveData data;
            if (!SaveManager::load("save.txt", data))
            {
                std::cout << "Load failed" << std::endl;
                continue;
            }

            if (data.generatorType == 0)
            {
                FixedLevels gen("levels.txt");
                if (!gen.fileOk()) { std::cout << "levels.txt missing" << std::endl; continue; }
                runLoadWithLogger(gen, data, reader, renderer);
            }
            else if (data.generatorType == 1)
            {
                runLoadWithLogger(RandomLevels(data.totalLevels), data, reader, renderer);
            }
            else
            {
                EndlessLevels gen;
                runLoadWithLogger(gen, data, reader, renderer);
            }
            continue;
        }
        if (choice != 1)
        {
            std::cout << "Invalid choice" << std::endl;
            continue;
        }

        std::cout << "Mode: 1 - fixed, 2 - random, 3 - endless: ";
        int mode;
        std::cin >> mode;

        std::cout << "Start ability:" << std::endl;
        std::cout << "1 - Strike around" << std::endl;
        std::cout << "2 - Long strike" << std::endl;
        std::cout << "3 - Healing" << std::endl;
        std::cout << "4 - Teleportation" << std::endl;
        std::cout << "Choice: ";
        int abChoice;
        std::cin >> abChoice;
        int ab = abChoice - 1;
        if (ab < 0 || ab >= ABILITY_COUNT)
            ab = 0;

        if (mode == 1)
        {
            FixedLevels gen("levels.txt");
            if (!gen.fileOk()) { std::cout << "levels.txt missing" << std::endl; continue; }
            runGameWithLogger(gen, ab, split, mask, reader, renderer);
        }
        else if (mode == 2)
        {
            runGameWithLogger(RandomLevels(5), ab, split, mask, reader, renderer);
        }
        else
        {
            EndlessLevels gen;
            runGameWithLogger(gen, ab, split, mask, reader, renderer);
        }
    }

    return 0;
}
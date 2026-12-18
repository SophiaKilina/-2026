#pragma once
#include <string>
#include <fstream>

class LoggerBase
{
public:
    enum Channel { CH_GAME_ERR=1,CH_PROG_ERR=2,CH_GAME_INFO=4,CH_PROG_INFO=8 };

    LoggerBase():mask(0){}
    virtual ~LoggerBase(){}

    void setEnabled(unsigned m){mask=m;}
    unsigned getEnabled() const { return mask; }

    void programInfo(const std::string&msg){write(CH_PROG_INFO,"[PROGRAM INFO] ",msg,false);}
    void gameInfo(const std::string&msg){write(CH_GAME_INFO,"[GAME INFO] ",msg,false);}
    void programError(const std::string&msg){write(CH_PROG_ERR,"[PROGRAM ERROR] ",msg,true);}
    void gameError(const std::string&msg){write(CH_GAME_ERR,"[GAME ERROR] ",msg,true);}

protected:
    unsigned mask;
    virtual void write(unsigned ch,const std::string&tag,
                       const std::string&msg,bool isErr)=0;
};

class SingleFileLogger:public LoggerBase
{
protected:
    void write(unsigned ch,const std::string&tag,
               const std::string&msg,bool) override
    {
        if(!(mask&ch)) return;
        if(!fout.is_open()) fout.open("game.log",std::ios::app);
        fout<<tag<<msg<<"\n";
    }
    std::ofstream fout;
};

class SplitFileLogger:public LoggerBase
{
protected:
    void write(unsigned ch,const std::string&tag,
               const std::string&msg,bool isErr) override
    {
        if(!(mask&ch)) return;
        std::ofstream&f=isErr?ferr:finf;
        if(!f.is_open()) f.open(isErr?"game_errors.log":"game_info.log",std::ios::app);
        f<<tag<<msg<<"\n";
    }
    std::ofstream finf,ferr;
};
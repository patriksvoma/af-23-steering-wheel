/*
    App template

    Authors:
    Jakub Aldorf
*/

#ifndef APP_H
#define APP_H
class App
{
public:
    virtual void init() = 0;
    virtual void update() = 0;
};

#endif
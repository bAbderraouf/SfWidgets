#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/audio.hpp>
#include <iostream>
#include <ctime>
#include <string>
#include <vector>
#include "Windows.h"
#include "SfBoutton.h"
#include "SfWidget.hpp"
#include "SfTextEdit.hpp"
#include "SfCheckBox.h"


int main()
{
    //===================
    // create the window
    //===================
    sf::RenderWindow window(sf::VideoMode({ 680, 680 }), "Raouf's SFML Widgets");
    window.setPosition(sf::Vector2i(0, 0));

    //======================
    // creation de bouttons
    //======================
    sf::Vector2f sizeBtn(80, 40), posBtn(20, 10), pas(10, 10);
    std::string names[] = {"hide" , "show" , "show" , "desable" ,
                            "show" , "06", "07" , "08" , 
                            "09" , "10", "11" , "12"};
    Rf::SfButton *Btns[84];
    sf::Color orange(255, 165, 0), fondDecran = sf::Color::Black;
    Rf::SfTextEdit textEdit;
    Rf::SfCheckBox cbx;
    cbx.setPosition(sf::Vector2f(400, 20));
    cbx.setText("Change background color");
 

    std::vector<sf::Color> colors = { sf::Color::Black,
                                    sf::Color::Blue,
                                    sf::Color::Cyan,
                                    sf::Color::Red,
                                    sf::Color::Green,
                                    sf::Color::White,
                                    sf::Color::Yellow,
                                    sf::Color::Magenta,
                                    sf::Color::Transparent,
                                    orange };
    int k = 0;

    std::string str = textEdit.getText();

    posBtn.y += 25;
    for (int i = 0; i < 84; i++)
    { 
        Btns[i] = new Rf::SfButton(sizeBtn, posBtn, (i>4) ? std::string(1,(char)(i+'65')) : names[i]);
        Btns[i]->set_onClickedFillcolor(orange);
        Btns[i]->set_onClickedOutlineColor(sf::Color::Yellow);
        Btns[i]->setFillColor(sf::Color::Black);
        Btns[i]->setOutlineColor(sf::Color::Transparent);
        Btns[i]->setDesableOutlineColor(sf::Color::Transparent);
        Btns[i]->setTextColor(sf::Color::White);
        Btns[i]->setOnClickedSound("buttonHovered.mp3");
        Btns[i]->setOnHoveredSound("stop.mp3");
        //std::cout << Btns[i]->getText() << std::endl;
        // update position
        posBtn.x = posBtn.x + sizeBtn.x + pas.x;

        if ((i+1) % 7 == 0)
        {
            posBtn.y = posBtn.y + sizeBtn.y + pas.y;
            if (i == 6)
                posBtn.y += 10;
            posBtn.x = 20;
        }
    }

    //==============================================================

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();

            //--------------------------
            // reset color
            //----------------------------
            if (event.type == sf::Event::KeyPressed)
                for (auto e : Btns)
                    e->setFillColor(sf::Color::Black);

            //----------------------------------------------------------
            // set buttons states (clicked, hovered, desabled)
            //----------------------------------------------------------
            for (auto btn : Btns)
                btn->setState(event, window);

            //textEdit
            textEdit.setState(event, window);

            //cbx
            cbx.setState(event, window);
        }


        //update states
        
        // textEdit
        // on textEdit clicked ( this code is equivalent to signal slot)
 
        textEdit.setOnclickCallback([&cbx, &textEdit, &fondDecran , &orange , &colors , &k]() {
            std::cout << textEdit.getText() << std::endl;
            fondDecran = sf::Color::Black;  
            });

        // buttons
        // on boutton clicked ( this code is equivalent to signal slot)
        
        Btns[80]->setText("Color");
        Btns[81]->setText("Space");
        Btns[82]->setText("<-");
        Btns[83]->setText("EFC");
        
        for (int n = 0 ; n < 84 ; n++)
        {
            Btns[n]->setOnclickCallback([=,&cbx, &fondDecran, &textEdit,&str , &k]() {
                if (n == 8)
                    Btns[10]->setFillColor(sf::Color::Red);
                if (n == 0)
                    Btns[2]->hide();
                if (n == 1)
                    Btns[2]->show();
                if (n == 3)
                    Btns[2]->disable();
                if (n == 4)
                    Btns[2]->enable();
                if(n==82)
                    if(!str.empty())
                        str.pop_back();
                if (n == 80)
                    if (!cbx.isChecked())
                        fondDecran = sf::Color::Black;
                    else
                        fondDecran = colors[k];

                    k = (k == colors.size() - 1) ? 0 : ++k;
                if (n == 81)
                    str +=" ";
                if (n == 83)
                    str = "";
                if(n!= 81 && n!=82 && n!=83 && n!=80 && n!=0 && n != 1 && n != 2 && n != 3 && n!=4)
                    str = str + Btns[n]->getText();
                textEdit.setText(str);
                });
        }


        //===================================================
        // clear the window 
        //===================================================
        window.clear(fondDecran);

        //===================================================
        // draw everything here...
        //===================================================
        for (auto e : Btns)
            e->draw(window);
        textEdit.draw(window);
        cbx.draw(window);

        //===================================================
        // end the current frame
        //===================================================
        window.display();

    }

    return 0;
}

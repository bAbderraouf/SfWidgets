#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/audio.hpp>
#include <iostream>
#include <ctime>
#include <string>
#include "Windows.h"
#include "SfBoutton.h"
#include "SfWidget.hpp"
#include "SFLabel.hpp"
#include "SfCheckBox.h"


int main()
{
    //===================
    // create the window
    //===================
    sf::RenderWindow window(sf::VideoMode({ 680, 680 }), "Raouf's Analog Clock");
    window.setPosition(sf::Vector2i(0, 0));

    //======================
    // creation de bouttons
    //======================
    sf::Vector2f sizeBtn(80, 40), posBtn(20, 10), pas(10, 10);
    std::string names[] = {"hide 3" , "show 3" , "show 3" , "desable" ,
                            "show 3" , "06", "07" , "08" , 
                            "09" , "10", "11" , "12"};
    Rf::SfButton *Btns[84];
    sf::Color orange(255, 165, 0);
    Rf::SfLabel label;
    Rf::SfCheckBox cbx;
    cbx.setOutlineColor(sf::Color::White);
    cbx.setFillColor(sf::Color::Black);
    cbx.setTextColor(sf::Color::White);
    cbx.setPosition(sf::Vector2f(400, 20));
    cbx.set_onClickedFillcolor(sf::Color::Blue);

    std::string str = label.getText();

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

            //label
            label.setState(event, window);

            //cbx
            cbx.setState(event, window);
        }


        //update states
        // label
        label.setOnclickCallback([&]() {
            std::cout << label.getText() << std::endl;
            });
        // buttons
        
        Btns[81]->setText("Space");
        Btns[82]->setText("<-");
        Btns[82]->setSize(sf::Vector2f(100, 40));
        Btns[83]->setText("EFC");
        
        for (int n = 0 ; n < 84 ; n++)
        {
            Btns[n]->setOnclickCallback([=, &label,&str]() {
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
                if (n == 81)
                    str +=" ";
                if (n == 83)
                    str = "";
                if(n!= 81 && n!=82 && n!=83)
                    str = str + Btns[n]->getText();
                label.setText(str);
                });

                // --------------------------------------------
                // on boutton clicked ( this code is equivalent to signal slot)

                //Btns[n]->setText(std::to_string(n + 1));
                // Btns[(n != 0) ? n - 1 : 90]->hide();
                //Btns[(n != 90) ? n + 1 : 0]->show();

                // operation
                //wins[j] = new sf::RenderWindow(sf::VideoMode({ 100, 80 }), "Raouf's" + std::to_string(j));
                //wins[j]->setPosition(sf::Vector2i(750 + j, 50+j));

                // --------------------------------------------

        }


        //===================================================
        // clear the window 
        //===================================================
        window.clear(sf::Color::Black);

        //===================================================
        // draw everything here...
        //===================================================
        for (auto e : Btns)
            e->draw(window);
        label.draw(window);
        cbx.draw(window);

        //===================================================
        // end the current frame
        //===================================================
        window.display();

    }

    return 0;
}

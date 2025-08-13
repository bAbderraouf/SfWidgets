#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <functional>
#include "Sfwidget.hpp"


namespace Rf {

	class SfButton
	{
	public:

		//------------------------
		// constructors / destructors
		//------------------------
		SfButton()
		{
			init();
		}

		SfButton(	sf::Vector2f size,
					sf::Vector2f pos =			sf::Vector2f(0, 0),
					std::string txt =			"Boutton") 
					: SfButton() // call 1st constructor
		{

			//------------------------
			// pos / size / text
			//------------------------
			m_pos = pos;
			m_text.setString(txt);
			m_size = size;

			m_shape.setSize(m_size);
			m_shape.setPosition(m_pos);
			m_shape.setOutlineThickness(2.f);

			//------------------------
			// text
			//------------------------
			setCenterText();
		}

		~SfButton()
		{
		}

		//------------------------
		// INIT
		//------------------------
		void init()
		{
			//------------------------
			// init default values, 
			// state, pos
			//------------------------
			initDefault();

			//------------------------
			// text
			//------------------------
			intiText();

			//------------------------
			// sound
			//------------------------
			initSound();

			//------------------------
			// flags
			//------------------------
			initFlags();

			//------------------------
			//colors
			//------------------------
			initColors();

		}

		void initDefault()
		{
			//------------------------
			// default values (color)
			//------------------------
			m_stDefaultValues.loadDefaultValues();
			
			//------------------------
			// callback function
			//------------------------
			m_onClickCallback = m_stDefaultValues.onClickCallback;

			//------------------------
			// state 
			//-----------------------
			m_enWidgetState = m_stDefaultValues.widgetState;

			//------------------------
			// pos / size / text
			//------------------------
			m_pos = m_stDefaultValues.pos;
			m_size = m_stDefaultValues.size;
			m_text.setString(m_stDefaultValues.text);

			m_shape.setSize(m_size);
			m_shape.setPosition(m_pos);
			m_shape.setOutlineThickness(2.f);
		}

		void intiText()
		{
			//------------------------
			// text
			//------------------------
			m_font.loadFromFile("Telephone-Italic.ttf");
			m_text.setFont(m_font);
			m_text.setCharacterSize(20);
			m_text.setFillColor(m_textColor);
			setCenterText();
		}
		
		void initSound()
		{
			//------------------------
			// sound
			//------------------------
			if (!m_bufferWidgetPressed.loadFromFile("buttonPressed.mp3")) {
				std::cout << "Erreur chargement du son\n";
			}
			m_soundWidgetPresed.setBuffer(m_bufferWidgetPressed);

			if (!m_bufferWidgetHovered.loadFromFile("buttonHovered.mp3")) {
				std::cout << "Erreur chargement du son\n";
			}
			m_soundWidgetHovered.setBuffer(m_bufferWidgetHovered);
		}

		void initColors()
		{
			
			// normal state colors
			m_fillColor = m_stDefaultValues.fillColor,
			m_outlineColor = m_stDefaultValues.outlineColor,
			m_textColor = m_stDefaultValues.textColor,

			// disable colors
			m_disableFillColor = m_stDefaultValues.disableFillColor,
			m_disableOutlineColor = m_stDefaultValues.disableOutlineColor,
			m_disableTextColor = m_stDefaultValues.disableTextColor,

			// on clicked colors
			m_onClickedFillcolor = m_stDefaultValues.onClickedFillcolor,
			m_onClickedOutlineColor = m_stDefaultValues.onClickedOutlineColor,
			m_onClickedTextColor = m_stDefaultValues.onClickedTextColor;

			m_shape.setFillColor(m_fillColor);
			m_shape.setOutlineColor(m_outlineColor);
		}

		void initFlags()
		{
			//------------------------
			// flags
			//------------------------
			m_isVisible = m_stDefaultValues.isVisible;
			m_isEnabled = m_stDefaultValues.isEnabled;
			m_isHovered = m_stDefaultValues.isHovered;
			m_isFirstHovering = m_stDefaultValues.isFirstHovering;
		}

		//------------------------
		// Update 
		//------------------------
		void applyColors()
		{

			int red = m_fillColor.r,
				blue = m_fillColor.b,
				green = m_fillColor.g,
				brigtness = 25;

			sf::Color bright((red + brigtness) > 255 ? 255 : red + brigtness,
				(green + brigtness) > 255 ? 255 : green + brigtness,
				(blue + brigtness) > 255 ? 255 : blue + brigtness);

			switch (m_enWidgetState)
			{
			case Rf::SfButton::NORMAL:
				m_shape.setOutlineColor(m_outlineColor);
				m_shape.setFillColor(m_fillColor);
				m_text.setFillColor(m_textColor);
				break;
			case Rf::SfButton::CLICKED:
				m_shape.setOutlineColor(m_onClickedOutlineColor);
				m_shape.setFillColor(m_onClickedFillcolor);
				m_text.setFillColor(m_onClickedTextColor);
				break;
			case Rf::SfButton::DISABLED:
				m_shape.setOutlineColor(m_disableOutlineColor);
				m_shape.setFillColor(m_disableFillColor);
				m_text.setFillColor(m_disableTextColor);
				break;
			case Rf::SfButton::HOVERED:
				m_shape.setFillColor(bright);
				break;
			default:
				m_shape.setOutlineColor(m_outlineColor);
				m_shape.setFillColor(m_fillColor);
				m_text.setFillColor(m_textColor);
				break;

			}
		}

		void setState(sf::Event event, sf::RenderWindow& window)
		{
			if (!isEnabled() || !isVisible())
				return;

			if (isHovered(window))
				setHovered(window);

			if (!isHovered(window))
				setNotHovered();

			if (isClicked(event, window))
				setClicked();

			if (isReleased(event, window))
				setRealeased();
		}

		//------------------------
		// Draw
		//------------------------
		void draw(sf::RenderWindow& window)
		{
			if (this->isVisible())
			{
				applyColors();
				window.draw(m_shape);
				window.draw(m_text);
			}
		}

		//------------------------
		//  logic
		//------------------------
		void hide(bool flag_disableTheWidget = true)
		{
			// Note : by default the hidden button is disabled (not functional)
			//		  to enable it => we should set "flag_disableTheButton to false"

			if (flag_disableTheWidget)
				this->disable();
			else
				this->enable();
			m_isVisible = false;
		}

		void show(bool flag_enableTheWidget = true)
		{
			// Note : by default the button is showed in an enabled state
			//		  to disable it => we should set "flag_enableTheButton to false"

			if (flag_enableTheWidget)
				this->enable();
			else
				this->disable();
			m_isVisible = true;
		}

		bool isVisible() const
		{
			return m_isVisible;
		}

		void disable()
		{
			//-------------
			//button state 
			//-------------
			m_enWidgetState = widgetState::DISABLED;
			m_isEnabled = false;
			m_shape.setFillColor(m_disableFillColor);
			m_shape.setOutlineColor(m_disableTextColor);
			m_text.setFillColor(m_disableTextColor);
		}

		void enable()
		{
			//-------------
			// button state
			//-------------
			if (m_enWidgetState == widgetState::DISABLED)
			{
				m_enWidgetState = widgetState::NORMAL;
				m_isEnabled = true;
				m_shape.setFillColor(m_fillColor);
				m_shape.setOutlineColor(m_outlineColor);
				m_text.setFillColor(m_textColor);
			}
		}

		bool isEnabled() const
		{
			return m_isEnabled;
		}

		bool isHovered(sf::RenderWindow& window)
		{
			sf::Vector2i mousePositionEnPixels = sf::Mouse::getPosition(window);
			sf::Vector2f mousePosition = window.mapPixelToCoords(mousePositionEnPixels);

			if (m_shape.getGlobalBounds().contains(mousePosition))
			{
				if (!m_isHovered) // first hover
					m_isFirstHovering = true;
				m_isHovered = true;
				return true;
			}

			return false;
		}

		bool isClicked(sf::Event& event, sf::RenderWindow& window)
		{
			if (isEnabled())
				if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
					if (isHovered(window))
						return true;
			return false;
		}

		bool isReleased(sf::Event& event, sf::RenderWindow& window) const
		{
			if (isEnabled())
				// no nead to be hoverd when realeased
				if (event.type == sf::Event::MouseButtonReleased && event.mouseButton.button == sf::Mouse::Left)
					return true;
			return false;
		}

		void setHovered(sf::RenderWindow& window)
		{
			if (m_enWidgetState == widgetState::NORMAL)
			{
				m_enWidgetState = widgetState::HOVERED;

				if (m_isFirstHovering)
				{
					m_soundWidgetHovered.play();
					m_isFirstHovering = false;
				}
			}
		}

		void setNotHovered()
		{
			if (m_enWidgetState == widgetState::HOVERED)
			{
				m_enWidgetState = widgetState::NORMAL;
				m_isHovered = false;
			}
		}

		void setClicked()
		{
			// --------------------------------------------
			// show the action "button clicked" to the user
			if (m_enWidgetState == widgetState::NORMAL || m_enWidgetState == widgetState::HOVERED)
			{
				m_enWidgetState = widgetState::CLICKED;
				m_soundWidgetPresed.play();

				// onClickCallback
				if (m_onClickCallback)
					m_onClickCallback();
			}
		}

		void setRealeased()
		{
			// --------------------------------------------
			// show the action "button realeased" to the user

			m_enWidgetState = widgetState::NORMAL;

		}

		void setOnclickCallback(std::function<void()> callback)
		{
			m_onClickCallback = callback;
		}

		//------------------------
		// Seters
		//------------------------
		void setTextColor(sf::Color color)
		{
			m_textColor = color;
		}

		void setFillColor(sf::Color color)
		{
			m_fillColor = color;
		}

		void setOutlineColor(sf::Color color)
		{
			m_outlineColor = color;
		}

		void setDesableFillColor(sf::Color color)
		{
			m_disableFillColor = color;
		}

		void setDesableOutlineColor(sf::Color color)
		{
			m_disableOutlineColor = color;
		}

		void setDesableTextColor(sf::Color color)
		{
			m_disableTextColor = color;
		}
		
		void set_onClickedFillcolor(sf::Color color)
		{
			m_onClickedFillcolor = color;
		}

		void set_onClickedOutlineColor(sf::Color color)
		{
			m_onClickedOutlineColor = color;
		}

		void set_onClickedTextColor(sf::Color color)
		{
			m_onClickedTextColor = color;
		}

		void setPosition(sf::Vector2f pos)
		{
			m_pos = pos;
			m_shape.setPosition(m_pos);
			setCenterText();
		}

		void setSize(sf::Vector2f size)
		{
			m_size = size;
			m_shape.setSize(m_size);
			setCenterText();
		}

		void setText(std::string txt)
		{
			m_text.setString(txt);
			setCenterText();
		}

		void setFont(sf::Font font)
		{
			m_font = font;
			m_text.setFont(m_font);
		}

		void setOnClickedSound(std::string path)
		{
			if (!m_bufferWidgetPressed.loadFromFile(path)) {
				std::cout << "Erreur chargement du son\n";
			}
			m_soundWidgetPresed.setBuffer(m_bufferWidgetPressed);
		}

		void setOnHoveredSound(std::string path)
		{
			if (!m_bufferWidgetHovered.loadFromFile(path)) {
				std::cout << "Erreur chargement du son\n";
			}
			m_soundWidgetHovered.setBuffer(m_bufferWidgetHovered);
		}

		//------------------------
		// Geters
		//------------------------
		sf::Color getTextColor()
		{
			return m_text.getFillColor();
		}

		sf::Color getFillColor()
		{
			return m_shape.getFillColor();
		}

		sf::Color getOutlineColor()
		{
			return m_shape.getOutlineColor();
		}

		sf::Color getDesableFillColor()
		{
			return m_disableFillColor;
		}

		sf::Color getDesableOutlineColor()
		{
			return m_disableOutlineColor;
		}

		sf::Color getDesableTextColor()
		{
			return m_disableTextColor;
		}

		sf::Color get_onClickedFillcolor()
		{
			return m_onClickedFillcolor;
		}

		sf::Color get_onClickedOutlineColor()
		{
			return m_onClickedOutlineColor;
		}

		sf::Color get_onClickedTextColor()
		{
			return m_onClickedTextColor;
		}

		sf::Vector2f getPosition()
		{
			return m_pos;
		}

		sf::Vector2f getSize()
		{
			return m_size;
		}

		std::string getText()
		{
			return m_text.getString();
		}
		
	private:
		
		//------------------------
		// variables
		//------------------------

		enum widgetState { NORMAL = 1, CLICKED = 2,  DISABLED=3, HOVERED =4};
		widgetState m_enWidgetState;
		std::function <void()> m_onClickCallback ;

		sf::Vector2f	m_size, 
						m_pos;
		sf::Text m_text;
		sf::RectangleShape m_shape;
		sf::Font m_font;

		sf::Color
			// normal state colors
			m_fillColor,
			m_outlineColor,
			m_textColor,

			// disable colors
			m_disableFillColor,
			m_disableOutlineColor,
			m_disableTextColor,

			// on clicked colors
			m_onClickedFillcolor,
			m_onClickedOutlineColor,
			m_onClickedTextColor;

		bool	m_isVisible,
				m_isEnabled,
				m_isHovered,
				m_isFirstHovering;


		// son
		sf::SoundBuffer m_bufferWidgetPressed , m_bufferWidgetHovered;
		sf::Sound m_soundWidgetPresed, m_soundWidgetHovered;
		
		
		struct StDefaultValues 
		{
			widgetState  widgetState;

			std::function <void()> onClickCallback;

			bool			isVisible,
							isEnabled, 
							isHovered,
							isFirstHovering;
			sf::Vector2f	pos,
							size;
			std::string		text;
			
			sf::Color	
				gray,
				mdlGray,

				// normal state colors
				fillColor,
				outlineColor,
				textColor,

				// disable colors
				disableFillColor,
				disableOutlineColor,
				disableTextColor,

				// on clicked colors
				onClickedFillcolor,
				onClickedOutlineColor,
				onClickedTextColor;

				// constructor
			void loadDefaultValues()
			{	
				onClickCallback = nullptr;
				//widget state 
				widgetState = widgetState::NORMAL;
				// pos / text / size
				pos = sf::Vector2f(5, 5);
				size = sf::Vector2f(80, 40);
				text = "Boutton";

				// useful colors
				gray	= sf::Color(200, 200, 200);
				mdlGray = sf::Color(128, 128, 128);

				// normal state colors
				fillColor		= sf::Color::White;
				outlineColor	= sf::Color::Black;
				textColor		= sf::Color::Black;

				// disable colors
				disableFillColor	= mdlGray;
				disableOutlineColor = gray;
				disableTextColor	= gray;

					// on clicked colors
				onClickedFillcolor		= sf::Color::Black;
				onClickedOutlineColor   = sf::Color::White;
				onClickedTextColor		= sf::Color::White;

				isVisible = true;
				isEnabled = true;
				isHovered = false,
				isFirstHovering = false;
			}

		};
		StDefaultValues m_stDefaultValues;

		void setCenterText()
		{
			sf::FloatRect  textBounds = m_text.getLocalBounds();
		
			m_text.setOrigin((textBounds.left + textBounds.width) / 2, (textBounds.top + textBounds.height) / 2);
			m_text.setPosition(m_pos.x + m_size.x / 2, m_pos.y + m_size.y / 2);
		}

	};

}
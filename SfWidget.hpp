#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <functional>


namespace Rf {

	class SfWidget
	{
	public:

		//------------------------
		// constructors / destructors
		//------------------------
		SfWidget()
		{
		}

		~SfWidget()
		{
		}

		//------------------------
		// INIT
		//------------------------
		virtual void init() = 0;
		
		virtual void intiText() = 0;

		virtual void initColors() = 0;
	
		virtual void initFlags() = 0;
		
		//------------------------
		// Update 
		//------------------------
		virtual void applyColors() = 0;

		virtual void setState(sf::Event event, sf::RenderWindow& window) = 0;

		//------------------------
		// Draw
		//------------------------
		virtual void draw(sf::RenderWindow& window) = 0;

		//------------------------
		//  logic
		//------------------------
		virtual void hide(bool flag_disableWidget= true)
		{
			// Note : by default the hidden button is disabled (not functional)
			//		  to enable it => we should set "flag_disableTheButton to false"

			if (flag_disableWidget)
				this->disable();
			else
				this->enable();
			m_isVisible = false;
		}

		virtual void show(bool flag_enableWidget = true)
		{
			// Note : by default the button is showed in an enabled state
			//		  to disable it => we should set "flag_enableTheButton to false"

			if (flag_enableWidget)
				this->enable();
			else
				this->disable();
			m_isVisible = true;
		}

		virtual bool isVisible() const
		{
			return m_isVisible;
		}

		virtual void disable() = 0;

		virtual void enable() = 0;

		virtual bool isEnabled() const
		{
			return m_isEnabled;
		}

		virtual bool isHovered(sf::RenderWindow& window)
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

		virtual bool isClicked(sf::Event& event, sf::RenderWindow& window)
		{
			if (isEnabled())
				if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
					if (isHovered(window))
						return true;
			return false;
		}

		virtual bool isReleased(sf::Event& event, sf::RenderWindow& window) const
		{
			if (isEnabled())
				// no nead to be hoverd when realeased
				if (event.type == sf::Event::MouseButtonReleased && event.mouseButton.button == sf::Mouse::Left)
					return true;
			return false;
		}

		virtual void setHovered(sf::RenderWindow& window) = 0;

		virtual void setNotHovered() = 0;

		virtual void setClicked() = 0;

		virtual void setRealeased() = 0;

		virtual void setOnclickCallback(std::function<void()> callback)
		{
			m_onClickCallback = callback;
		}
		//------------------------
		// Seters
		//------------------------
		virtual void setTextColor(sf::Color color)
		{
			m_textColor = color;
		}

		virtual void setFillColor(sf::Color color)
		{
			m_fillColor = color;
		}

		virtual void setOutlineColor(sf::Color color)
		{
			m_outlineColor = color;
		}

		virtual void setDesableFillColor(sf::Color color)
		{
			m_disableFillColor = color;
		}

		virtual void setDesableOutlineColor(sf::Color color)
		{
			m_disableOutlineColor = color;
		}

		virtual void setDesableTextColor(sf::Color color)
		{
			m_disableTextColor = color;
		}

		virtual void set_onClickedFillcolor(sf::Color color)
		{
			m_onClickedFillcolor = color;
		}

		virtual void set_onClickedOutlineColor(sf::Color color)
		{
			m_onClickedOutlineColor = color;
		}

		virtual void set_onClickedTextColor(sf::Color color)
		{
			m_onClickedTextColor = color;
		}

		virtual void setPosition(sf::Vector2f pos) = 0;

		virtual void setSize(sf::Vector2f size) = 0;

		virtual void setText(std::string txt)
		{
			m_text.setString(txt);
		}

		virtual void setFont(sf::Font font)
		{
			m_font = font;
			m_text.setFont(m_font);
		}

		virtual void setOnClickedSound(std::string path) = 0;

		virtual void setOnHoveredSound(std::string path) = 0;

		//------------------------
		// Geters
		//------------------------
		virtual sf::Color getTextColor()
		{
			return m_text.getFillColor();
		}

		virtual sf::Color getFillColor()
		{
			return m_shape.getFillColor();
		}

		virtual sf::Color getOutlineColor()
		{
			return m_shape.getOutlineColor();
		}

		virtual sf::Color getDesableFillColor()
		{
			return m_disableFillColor;
		}

		virtual sf::Color getDesableOutlineColor()
		{
			return m_disableOutlineColor;
		}

		virtual sf::Color getDesableTextColor()
		{
			return m_disableTextColor;
		}

		virtual sf::Color get_onClickedFillcolor()
		{
			return m_onClickedFillcolor;
		}

		virtual sf::Color get_onClickedOutlineColor()
		{
			return m_onClickedOutlineColor;
		}

		virtual sf::Color get_onClickedTextColor()
		{
			return m_onClickedTextColor;
		}

		virtual sf::Vector2f getPosition()
		{
			return m_pos;
		}

		virtual sf::Vector2f getSize()
		{
			return m_size;
		}

		virtual std::string getText()
		{
			return m_text.getString();
		}

	protected:

		//------------------------
		// variables
		//------------------------

		enum widgetState { NORMAL = 1, CLICKED = 2, DISABLED = 3, HOVERED = 4 };
		widgetState m_enWidgetState;
		std::function <void()> m_onClickCallback;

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
		sf::SoundBuffer m_bufferWidgetPressed, m_bufferWidgetHovered;
		sf::Sound m_soundWidgetPresed, m_soundWidgetHovered;


		class widgetDefaultValues
		{
		public:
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
				lgtGray,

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

			// fucntion to be defined for loading deafault values
			virtual void loadDefaultValues() = 0;
		};
		//StDefaultValues m_stDefaultValues;


	};

}
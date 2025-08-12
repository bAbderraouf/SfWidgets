#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <functional>
#include "Sfwidget.hpp"

namespace Rf {

	class SfTextEdit : public  SfWidget 
	{
	public:

		//------------------------
		// constructors / destructors
		//------------------------
		SfTextEdit()
		{
			init();
		}

		SfTextEdit(sf::Vector2f size,
			sf::Vector2f pos = sf::Vector2f(0, 0),
			std::string txt = "TextEdit")
			: SfTextEdit() // call 1st constructor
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
			setTextFromRight();
		}

		~SfTextEdit()
		{
		}

		//------------------------
		// INIT
		//------------------------
		void init() override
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
			m_DefaultValues.loadDefaultValues();

			//------------------------
			// callback function
			//------------------------
			m_onClickCallback = m_DefaultValues.onClickCallback;

			//------------------------
			// state 
			//-----------------------
			m_enWidgetState = m_DefaultValues.widgetState;

			//------------------------
			// pos / size / text
			//------------------------
			m_pos = m_DefaultValues.pos;
			m_size = m_DefaultValues.size;
			m_text.setString(m_DefaultValues.text);

			m_shape.setSize(m_size);
			m_shape.setPosition(m_pos);
			m_shape.setOutlineThickness(2.f);
		}

		void intiText()  override
		{
			//------------------------
			// text
			//------------------------
			m_font.loadFromFile("digital-7.ttf");
			m_text.setFont(m_font);
			m_text.setCharacterSize(20);
			m_text.setFillColor(m_textColor);
			setTextFromRight();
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

		void initColors() override
		{

			// normal state colors
			m_fillColor = m_DefaultValues.fillColor,
			m_outlineColor = m_DefaultValues.outlineColor,
			m_textColor = m_DefaultValues.textColor,

			// disable colors
			m_disableFillColor = m_DefaultValues.disableFillColor,
			m_disableOutlineColor = m_DefaultValues.disableOutlineColor,
			m_disableTextColor = m_DefaultValues.disableTextColor,

			// on clicked colors
			m_onClickedFillcolor = m_DefaultValues.onClickedFillcolor,
			m_onClickedOutlineColor = m_DefaultValues.onClickedOutlineColor,
			m_onClickedTextColor = m_DefaultValues.onClickedTextColor;

			m_shape.setFillColor(m_fillColor);
			m_shape.setOutlineColor(m_outlineColor);
		}

		void initFlags() override
		{
			//------------------------
			// flags
			//------------------------
			m_isVisible = m_DefaultValues.isVisible;
			m_isEnabled = m_DefaultValues.isEnabled;
			m_isHovered = m_DefaultValues.isHovered;
			m_isFirstHovering = m_DefaultValues.isFirstHovering;
		}

		//------------------------
		// Update 
		//------------------------
		void applyColors() override
		{
			switch (m_enWidgetState)
			{
			case Rf::SfTextEdit::NORMAL:
				m_shape.setOutlineColor(m_outlineColor);
				m_shape.setFillColor(m_fillColor);
				m_text.setFillColor(m_textColor);
				break;
			case Rf::SfTextEdit::CLICKED:
				m_shape.setOutlineColor(m_onClickedOutlineColor);
				m_shape.setFillColor(m_onClickedFillcolor);
				m_text.setFillColor(m_onClickedTextColor);
				break;
			case Rf::SfTextEdit::DISABLED:
				m_shape.setOutlineColor(m_disableOutlineColor);
				m_shape.setFillColor(m_disableFillColor);
				m_text.setFillColor(m_disableTextColor);
				break;
			case Rf::SfTextEdit::HOVERED:
				m_shape.setFillColor(m_DefaultValues.lgtGray);
				break;
			default:
				m_shape.setOutlineColor(m_outlineColor);
				m_shape.setFillColor(m_fillColor);
				m_text.setFillColor(m_textColor);
				break;

			}
		}

		void setState(sf::Event event, sf::RenderWindow& window) override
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
		void draw(sf::RenderWindow& window) override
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

		void disable() override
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

		void enable() override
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

		bool isEnabled() const override
		{
			return m_isEnabled;
		}

		bool isReleased(sf::Event& event, sf::RenderWindow& window) const
		{
			if (isEnabled())
				// no nead to be hoverd when realeased
				if (event.type == sf::Event::MouseButtonReleased && event.mouseButton.button == sf::Mouse::Left)
					return true;
			return false;
		}

		void setHovered(sf::RenderWindow& window)  override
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

		void setNotHovered() override
		{
			if (m_enWidgetState == widgetState::HOVERED)
			{
				m_enWidgetState = widgetState::NORMAL;
				m_isHovered = false;
			}
		}

		void setClicked() override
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

		void setRealeased() override
		{
			// --------------------------------------------
			// show the action "button realeased" to the user

			m_enWidgetState = widgetState::NORMAL;

		}

		
		//------------------------
		// Seters
		//------------------------
		void setPosition(sf::Vector2f pos) override
		{
			m_pos = pos;
			m_shape.setPosition(m_pos);
			setTextFromRight();
		}

		void setSize(sf::Vector2f size) override
		{
			m_size = size;
			m_shape.setSize(m_size);
			setTextFromRight();
		}

		void setOnClickedSound(std::string path) override
		{
			if (!m_bufferWidgetPressed.loadFromFile(path)) {
				std::cout << "Erreur chargement du son\n";
			}
			m_soundWidgetPresed.setBuffer(m_bufferWidgetPressed);
		}

		void setOnHoveredSound(std::string path) override
		{
			if (!m_bufferWidgetHovered.loadFromFile(path)) {
				std::cout << "Erreur chargement du son\n";
			}
			m_soundWidgetHovered.setBuffer(m_bufferWidgetHovered);
		}

		//------------------------
		// Geters
		//------------------------

	private:

		//------------------------
		// variables
		//------------------------
		bool m_isSelected;

		class TextEditDefaultValues : public  widgetDefaultValues
		{
		public:
			bool isSelected;
			
			// constructor
			void loadDefaultValues() override
			{
				onClickCallback = nullptr;
				//widget state 
				widgetState = widgetState::NORMAL;
				// pos / text / size
				pos = sf::Vector2f(5, 5);
				size = sf::Vector2f(200, 25);
				text = "TextEdit";

				// useful colors
				gray = sf::Color(200, 200, 200);
				mdlGray = sf::Color(128, 128, 128);
				lgtGray = sf::Color(220, 220, 220);

				// normal state colors
				fillColor = sf::Color::White;
				outlineColor = sf::Color::Black;
				textColor = sf::Color::Black;

				// disable colors
				disableFillColor = mdlGray;
				disableOutlineColor = gray;
				disableTextColor = gray;

				// on clicked colors
				onClickedFillcolor = sf::Color::White;
				onClickedOutlineColor = sf::Color::Black;
				onClickedTextColor = sf::Color::Black;

				isVisible = true;
				isEnabled = true;
				isHovered = false,
				isFirstHovering = false;
				//TextEdit
				isSelected = false;
			}

		};

		TextEditDefaultValues m_DefaultValues;

		void setTextFromRight()
		{
			int leftMargin = 2;

			sf::FloatRect  textBounds = m_text.getLocalBounds();

			m_text.setOrigin(textBounds.left , (textBounds.top + textBounds.height) / 2);
			m_text.setPosition(m_pos.x + leftMargin, m_pos.y + m_size.y / 2);
		}

		void setCenterText()
		{
			sf::FloatRect  textBounds = m_text.getLocalBounds();

			m_text.setOrigin((textBounds.left + textBounds.width) / 2, (textBounds.top + textBounds.height) / 2);
			m_text.setPosition(m_pos.x + m_size.x / 2, m_pos.y + m_size.y / 2);
		}

	};

}
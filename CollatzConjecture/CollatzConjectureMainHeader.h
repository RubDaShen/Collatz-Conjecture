#pragma once
#include <iostream>

using namespace std;
using namespace System;
using namespace System::Drawing;

class CollatzConjecture
{
public:
	CollatzConjecture(int, int, int, unsigned short, int, int);
	virtual ~CollatzConjecture();

	// F U N C T I O N S !
	inline void drawLine(Graphics^);
	inline void doMath();

	// S E T T E R S    &    G E T T E R S !
	inline void SET_xPos(int);
	inline void SET_yPos(int);
	inline void SET_colorID(unsigned short);
	inline void SET_inputNumber(int);
	inline void SET_thickness(int);

	inline int GET_xPos();
	inline int GET_yPos();
	inline unsigned short GET_colorID();
	inline int GET_inputNumber();
	inline int GET_thickness();

private:
	int xPos, yPos;
	int inputNumber;
	unsigned short colorID;
	int thickness;
	int WindowsHeight_, WindowsWidth_;
};

CollatzConjecture::CollatzConjecture(int _inputNumber, int _xPos, int _yPos, unsigned short _colorID, int _WindowsHeight_, int _WindowsWidth_)
{
	this->inputNumber = _inputNumber;
	this->xPos = _xPos;
	this->yPos = _yPos;
	this->colorID = _colorID;
	this->thickness = 5;
	this->WindowsHeight_ = _WindowsHeight_;
	this->WindowsWidth_ = _WindowsWidth_;
}
CollatzConjecture::~CollatzConjecture(){}

// F U N C T I O N S !
inline void CollatzConjecture::drawLine(Graphics^ theGrapher)
{
	Color theColor;

	switch (this->colorID)
	{
	case 0:
		theColor = Color::Pink;
		break;

	case 1:
		theColor = Color::Red;
		break;

	case 2:
		theColor = Color::Orange;
		break;

	case 3:
		theColor = Color::Yellow;
		break;

	case 4:
		theColor = Color::LightGreen;
		break;

	case 5:
		theColor = Color::Cyan;
		break;

	case 6:
		theColor = Color::Magenta;
		break;

	default:
		theColor = Color::White;
		break;
	}

	Pen^ thePen = gcnew Pen(theColor, this->thickness);

	Point theFirstPoint = Point(this->xPos, this->yPos);
	this->doMath();
	Point theSecondPoint = Point(this->xPos, this->yPos);

	theGrapher->DrawLine(thePen, theFirstPoint, theSecondPoint);
}
inline void CollatzConjecture::doMath()
{
	if ((this->inputNumber % 2) == 0)
	{
		this->inputNumber = this->inputNumber / 2;
	}
	else
	{
		this->inputNumber = (this->inputNumber * 3) + 1;
	}

	this->xPos = this->xPos + 13;
	this->yPos = this->WindowsHeight_ - (this->inputNumber / 30);
}

// S E T T E R S    &    G E T T E R S !
inline void CollatzConjecture::SET_xPos(int _xPos)
{
	this->xPos = _xPos;
}
inline void CollatzConjecture::SET_yPos(int _yPos)
{
	this->yPos = _yPos;
}
inline void CollatzConjecture::SET_colorID(unsigned short _colorID)
{
	this->colorID = _colorID;
}
inline void CollatzConjecture::SET_inputNumber(int _inputNumber)
{
	this->inputNumber = _inputNumber;
}
inline void CollatzConjecture::SET_thickness(int _thickness)
{
	this->thickness = _thickness;
}

inline int CollatzConjecture::GET_xPos()
{
	return this->xPos;
}
inline int CollatzConjecture::GET_yPos()
{
	return this->yPos;
}
inline unsigned short CollatzConjecture::GET_colorID()
{
	return this->colorID;
}
inline int CollatzConjecture::GET_inputNumber()
{
	return this->inputNumber;
}
inline int CollatzConjecture::GET_thickness()
{
	return this->thickness;
}
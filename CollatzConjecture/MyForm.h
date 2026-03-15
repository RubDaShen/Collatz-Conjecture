#pragma once
#include "CollatzConjectureMainHeader.h"

namespace CollatzConjecture_
{
	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	public ref class MyForm : public System::Windows::Forms::Form
	{
	public:
		MyForm(void)
		{
			InitializeComponent();

			this->theGrapher = this->CreateGraphics();
			this->theConjecture = new CollatzConjecture(0, 10, ClientRectangle.Height, 1, ClientRectangle.Height, ClientRectangle.Width);
		}

	protected:
		~MyForm()
		{
			if (components)
			{
				delete components;
			}
		}

	private: 
		System::ComponentModel::IContainer^ components;
		System::Windows::Forms::Timer^ theMainTimer;
		System::Windows::Forms::Label^ labelTest;
		System::Windows::Forms::Timer^ theBeginTimer;
		System::Windows::Forms::Label^ StartLabel;
		Graphics^ theGrapher;
		CollatzConjecture* theConjecture;
		Color theColor;

		int auxNum = 4;
		int theNumber = 1;
		int auxVar;
		bool isStarting = false;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->components = (gcnew System::ComponentModel::Container());
			this->theMainTimer = (gcnew System::Windows::Forms::Timer(this->components));
			this->labelTest = (gcnew System::Windows::Forms::Label());
			this->theBeginTimer = (gcnew System::Windows::Forms::Timer(this->components));
			this->StartLabel = (gcnew System::Windows::Forms::Label());
			this->SuspendLayout();
			// 
			// theMainTimer
			// 
			this->theMainTimer->Enabled = true;
			this->theMainTimer->Interval = 1;
			this->theMainTimer->Tick += gcnew System::EventHandler(this, &MyForm::theMainTimer_Tick);
			// 
			// labelTest
			// 
			this->labelTest->AutoSize = true;
			this->labelTest->Font = (gcnew System::Drawing::Font(L"Consolas", 15.70909F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->labelTest->ForeColor = System::Drawing::Color::White;
			this->labelTest->Location = System::Drawing::Point(474, 262);
			this->labelTest->Margin = System::Windows::Forms::Padding(8, 0, 8, 0);
			this->labelTest->Name = L"labelTest";
			this->labelTest->Size = System::Drawing::Size(298, 28);
			this->labelTest->TabIndex = 0;
			this->labelTest->Text = L"Waiting for service...";
			// 
			// theBeginTimer
			// 
			this->theBeginTimer->Enabled = true;
			this->theBeginTimer->Interval = 1000;
			this->theBeginTimer->Tick += gcnew System::EventHandler(this, &MyForm::theBeginTimer_Tick);
			// 
			// StartLabel
			// 
			this->StartLabel->AutoSize = true;
			this->StartLabel->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->StartLabel->Font = (gcnew System::Drawing::Font(L"Consolas", 18.32727F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->StartLabel->ForeColor = System::Drawing::Color::White;
			this->StartLabel->Location = System::Drawing::Point(444, 212);
			this->StartLabel->Name = L"StartLabel";
			this->StartLabel->Size = System::Drawing::Size(347, 35);
			this->StartLabel->TabIndex = 1;
			this->StartLabel->Text = L"Waiting for service...";
			// 
			// MyForm
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(17, 37);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->BackColor = System::Drawing::Color::Black;
			this->ClientSize = System::Drawing::Size(1483, 791);
			this->Controls->Add(this->StartLabel);
			this->Controls->Add(this->labelTest);
			this->Font = (gcnew System::Drawing::Font(L"Consolas", 20.29091F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->Margin = System::Windows::Forms::Padding(8, 9, 8, 9);
			this->Name = L"MyForm";
			this->Text = L"MyForm";
			this->Load += gcnew System::EventHandler(this, &MyForm::MyForm_Load);
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
	private: System::Void MyForm_Load(System::Object^ sender, System::EventArgs^ e)
	{
		// Nothing to see here...
	}
	private: System::Void theMainTimer_Tick(System::Object^ sender, System::EventArgs^ e)
	{
		if (isStarting)
		{
			// Rendered!!	
			if (this->theConjecture->GET_yPos() > (ClientRectangle.Height - 1))
			{
				switch ((this->theNumber + 1) % 7)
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

				this->labelTest->ForeColor = this->theColor;
				this->labelTest->Text = "You are seeing the number " + Convert::ToString(this->theNumber) + "!";

				this->theNumber = this->theNumber + 1;
				this->theConjecture->SET_colorID(this->theNumber % 7);
				this->theConjecture->SET_xPos(10);
				this->theConjecture->SET_yPos(ClientRectangle.Height - (this->theNumber / 15));
				this->theConjecture->SET_inputNumber(this->theNumber);
			}
			else
			{
				this->theConjecture->drawLine(this->theGrapher);
			}

			// Tick time, I guess...?
			this->auxNum = this->auxNum + 1;
		}
	}
	private: System::Void theBeginTimer_Tick(System::Object^ sender, System::EventArgs^ e)
	{
		if (this->auxNum == 4)
		{
			this->auxVar = this->labelTest->Location.X + 20;
			this->StartLabel->SetBounds(this->auxVar, this->StartLabel->Location.Y, ClientRectangle.Width, ClientRectangle.Height);
		}

		if (this->auxNum == 0)
		{
			this->isStarting = true;
		}

		this->auxNum = this->auxNum - 1;
		this->StartLabel->Text = "Starting in " + Convert::ToString(this->auxNum) + "...";

		if (this->auxNum == -1)
		{
			this->theBeginTimer->Stop();
			this->StartLabel->Hide();
		}
	}
};
}

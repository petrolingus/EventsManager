#pragma once

namespace EventsManager {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// <summary>
	/// Форма регистрации - открывается модально из формы входа.
	/// </summary>
	public ref class auth : public System::Windows::Forms::Form
	{
	public:
		auth(void)
		{
			InitializeComponent();
		}

		// Логин, введённый при регистрации - форма входа подставит его после закрытия.
		property String^ RegisteredLogin;

	protected:
		~auth()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Label^ labelTitle;
	private: System::Windows::Forms::Label^ labelFullName;
	private: System::Windows::Forms::Label^ labelEmail;
	private: System::Windows::Forms::Label^ labelLogin;
	private: System::Windows::Forms::Label^ labelPassword;
	private: System::Windows::Forms::TextBox^ textBoxFullName;
	private: System::Windows::Forms::TextBox^ textBoxEmail;
	private: System::Windows::Forms::TextBox^ textBoxLogin;
	private: System::Windows::Forms::TextBox^ textBoxPassword;
	private: System::Windows::Forms::Button^ buttonRegister;
	private: System::Windows::Forms::Button^ buttonBack;

	private:
		System::ComponentModel::Container ^components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->labelTitle = (gcnew System::Windows::Forms::Label());
			this->labelFullName = (gcnew System::Windows::Forms::Label());
			this->labelEmail = (gcnew System::Windows::Forms::Label());
			this->labelLogin = (gcnew System::Windows::Forms::Label());
			this->labelPassword = (gcnew System::Windows::Forms::Label());
			this->textBoxFullName = (gcnew System::Windows::Forms::TextBox());
			this->textBoxEmail = (gcnew System::Windows::Forms::TextBox());
			this->textBoxLogin = (gcnew System::Windows::Forms::TextBox());
			this->textBoxPassword = (gcnew System::Windows::Forms::TextBox());
			this->buttonRegister = (gcnew System::Windows::Forms::Button());
			this->buttonBack = (gcnew System::Windows::Forms::Button());
			this->SuspendLayout();
			//
			// labelTitle
			//
			this->labelTitle->Location = System::Drawing::Point(60, 24);
			this->labelTitle->Name = L"labelTitle";
			this->labelTitle->Size = System::Drawing::Size(240, 30);
			this->labelTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 14, System::Drawing::FontStyle::Bold));
			this->labelTitle->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
			this->labelTitle->Text = L"Регистрация";
			//
			// labelFullName
			//
			this->labelFullName->AutoSize = true;
			this->labelFullName->Location = System::Drawing::Point(60, 70);
			this->labelFullName->Name = L"labelFullName";
			this->labelFullName->Text = L"ФИО";
			//
			// textBoxFullName
			//
			this->textBoxFullName->Location = System::Drawing::Point(60, 88);
			this->textBoxFullName->Name = L"textBoxFullName";
			this->textBoxFullName->Size = System::Drawing::Size(240, 23);
			this->textBoxFullName->TabIndex = 0;
			//
			// labelEmail
			//
			this->labelEmail->AutoSize = true;
			this->labelEmail->Location = System::Drawing::Point(60, 124);
			this->labelEmail->Name = L"labelEmail";
			this->labelEmail->Text = L"Email";
			//
			// textBoxEmail
			//
			this->textBoxEmail->Location = System::Drawing::Point(60, 142);
			this->textBoxEmail->Name = L"textBoxEmail";
			this->textBoxEmail->Size = System::Drawing::Size(240, 23);
			this->textBoxEmail->TabIndex = 1;
			//
			// labelLogin
			//
			this->labelLogin->AutoSize = true;
			this->labelLogin->Location = System::Drawing::Point(60, 178);
			this->labelLogin->Name = L"labelLogin";
			this->labelLogin->Text = L"Логин";
			//
			// textBoxLogin
			//
			this->textBoxLogin->Location = System::Drawing::Point(60, 196);
			this->textBoxLogin->Name = L"textBoxLogin";
			this->textBoxLogin->Size = System::Drawing::Size(240, 23);
			this->textBoxLogin->TabIndex = 2;
			//
			// labelPassword
			//
			this->labelPassword->AutoSize = true;
			this->labelPassword->Location = System::Drawing::Point(60, 232);
			this->labelPassword->Name = L"labelPassword";
			this->labelPassword->Text = L"Пароль";
			//
			// textBoxPassword
			//
			this->textBoxPassword->Location = System::Drawing::Point(60, 250);
			this->textBoxPassword->Name = L"textBoxPassword";
			this->textBoxPassword->Size = System::Drawing::Size(240, 23);
			this->textBoxPassword->TabIndex = 3;
			this->textBoxPassword->UseSystemPasswordChar = true;
			//
			// buttonRegister
			//
			this->buttonRegister->Location = System::Drawing::Point(60, 296);
			this->buttonRegister->Name = L"buttonRegister";
			this->buttonRegister->Size = System::Drawing::Size(240, 32);
			this->buttonRegister->TabIndex = 4;
			this->buttonRegister->Text = L"Зарегистрироваться";
			this->buttonRegister->UseVisualStyleBackColor = true;
			this->buttonRegister->Click += gcnew System::EventHandler(this, &auth::buttonRegister_Click);
			//
			// buttonBack
			//
			this->buttonBack->Location = System::Drawing::Point(60, 338);
			this->buttonBack->Name = L"buttonBack";
			this->buttonBack->Size = System::Drawing::Size(240, 26);
			this->buttonBack->TabIndex = 5;
			this->buttonBack->Text = L"Назад ко входу";
			this->buttonBack->UseVisualStyleBackColor = true;
			this->buttonBack->Click += gcnew System::EventHandler(this, &auth::buttonBack_Click);
			//
			// auth
			//
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(360, 390);
			this->Controls->Add(this->labelTitle);
			this->Controls->Add(this->labelFullName);
			this->Controls->Add(this->textBoxFullName);
			this->Controls->Add(this->labelEmail);
			this->Controls->Add(this->textBoxEmail);
			this->Controls->Add(this->labelLogin);
			this->Controls->Add(this->textBoxLogin);
			this->Controls->Add(this->labelPassword);
			this->Controls->Add(this->textBoxPassword);
			this->Controls->Add(this->buttonRegister);
			this->Controls->Add(this->buttonBack);
			this->AcceptButton = this->buttonRegister;
			this->CancelButton = this->buttonBack;
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Name = L"auth";
			this->Text = L"Регистрация";
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion
	private: System::Void buttonRegister_Click(System::Object^ sender, System::EventArgs^ e);
	private: System::Void buttonBack_Click(System::Object^ sender, System::EventArgs^ e);
	};
}

#pragma once

namespace EventsManager {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// <summary>
	/// Форма входа - стартовый экран приложения.
	/// </summary>
	public ref class login : public System::Windows::Forms::Form
	{
	public:
		login(void)
		{
			InitializeComponent();
		}

		// Роль и логин успешно авторизованного пользователя - читает main после закрытия диалога.
		property System::String^ AuthRole;
		property System::String^ AuthUsername;

	protected:
		~login()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Label^ labelTitle;
	private: System::Windows::Forms::Label^ labelLogin;
	private: System::Windows::Forms::Label^ labelPassword;
	private: System::Windows::Forms::TextBox^ textBoxLogin;
	private: System::Windows::Forms::TextBox^ textBoxPassword;
	private: System::Windows::Forms::Button^ buttonLogin;
	private: System::Windows::Forms::LinkLabel^ linkRegister;

	private:
		System::ComponentModel::Container ^components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->labelTitle = (gcnew System::Windows::Forms::Label());
			this->labelLogin = (gcnew System::Windows::Forms::Label());
			this->labelPassword = (gcnew System::Windows::Forms::Label());
			this->textBoxLogin = (gcnew System::Windows::Forms::TextBox());
			this->textBoxPassword = (gcnew System::Windows::Forms::TextBox());
			this->buttonLogin = (gcnew System::Windows::Forms::Button());
			this->linkRegister = (gcnew System::Windows::Forms::LinkLabel());
			this->SuspendLayout();
			//
			// labelTitle
			//
			this->labelTitle->Location = System::Drawing::Point(60, 28);
			this->labelTitle->Name = L"labelTitle";
			this->labelTitle->Size = System::Drawing::Size(240, 30);
			this->labelTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 14, System::Drawing::FontStyle::Bold));
			this->labelTitle->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
			this->labelTitle->Text = L"Вход в систему";
			//
			// labelLogin
			//
			this->labelLogin->AutoSize = true;
			this->labelLogin->Location = System::Drawing::Point(60, 78);
			this->labelLogin->Name = L"labelLogin";
			this->labelLogin->Text = L"Логин";
			//
			// textBoxLogin
			//
			this->textBoxLogin->Location = System::Drawing::Point(60, 96);
			this->textBoxLogin->Name = L"textBoxLogin";
			this->textBoxLogin->Size = System::Drawing::Size(240, 23);
			this->textBoxLogin->TabIndex = 0;
			//
			// labelPassword
			//
			this->labelPassword->AutoSize = true;
			this->labelPassword->Location = System::Drawing::Point(60, 132);
			this->labelPassword->Name = L"labelPassword";
			this->labelPassword->Text = L"Пароль";
			//
			// textBoxPassword
			//
			this->textBoxPassword->Location = System::Drawing::Point(60, 150);
			this->textBoxPassword->Name = L"textBoxPassword";
			this->textBoxPassword->Size = System::Drawing::Size(240, 23);
			this->textBoxPassword->TabIndex = 1;
			this->textBoxPassword->UseSystemPasswordChar = true;
			//
			// buttonLogin
			//
			this->buttonLogin->Location = System::Drawing::Point(60, 194);
			this->buttonLogin->Name = L"buttonLogin";
			this->buttonLogin->Size = System::Drawing::Size(240, 32);
			this->buttonLogin->TabIndex = 2;
			this->buttonLogin->Text = L"Войти";
			this->buttonLogin->UseVisualStyleBackColor = true;
			this->buttonLogin->Click += gcnew System::EventHandler(this, &login::buttonLogin_Click);
			//
			// linkRegister
			//
			this->linkRegister->Location = System::Drawing::Point(60, 240);
			this->linkRegister->Name = L"linkRegister";
			this->linkRegister->Size = System::Drawing::Size(240, 18);
			this->linkRegister->TabIndex = 3;
			this->linkRegister->TabStop = true;
			this->linkRegister->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
			this->linkRegister->Text = L"Нет аккаунта? Зарегистрироваться";
			this->linkRegister->LinkClicked += gcnew System::Windows::Forms::LinkLabelLinkClickedEventHandler(this, &login::linkRegister_LinkClicked);
			//
			// login
			//
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(360, 290);
			this->Controls->Add(this->labelTitle);
			this->Controls->Add(this->labelLogin);
			this->Controls->Add(this->textBoxLogin);
			this->Controls->Add(this->labelPassword);
			this->Controls->Add(this->textBoxPassword);
			this->Controls->Add(this->buttonLogin);
			this->Controls->Add(this->linkRegister);
			this->AcceptButton = this->buttonLogin;
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Name = L"login";
			this->Text = L"Вход";
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion
	private: System::Void buttonLogin_Click(System::Object^ sender, System::EventArgs^ e);
	private: System::Void linkRegister_LinkClicked(System::Object^ sender, System::Windows::Forms::LinkLabelLinkClickedEventArgs^ e);
	};
}

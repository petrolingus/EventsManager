#pragma once

namespace EventsManager {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// <summary>
	/// Пользовательский режим: просмотр данных (только чтение) с выбором раздела,
	/// поиском и экспортом в Excel (CSV).
	/// </summary>
	public ref class usermain : public System::Windows::Forms::Form
	{
	public:
		usermain(void)
		{
			InitializeComponent();
		}

		// Логин вошедшего пользователя (передаётся из main) - выводим на форме.
		property System::String^ CurrentUser;
		// Выставляется true при нажатии "Выйти": main вернётся к форме входа (смена пользователя).
		property bool LogoutRequested;

	protected:
		~usermain()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Label^ labelTitle;
	private: System::Windows::Forms::Label^ labelUser;
	private: System::Windows::Forms::Label^ labelSection;
	private: System::Windows::Forms::Label^ labelSearch;
	private: System::Windows::Forms::ComboBox^ comboBox1;
	private: System::Windows::Forms::TextBox^ textBoxSearch;
	private: System::Windows::Forms::Button^ buttonReset;   // Сбросить поиск
	private: System::Windows::Forms::Button^ buttonExcel;   // Экспорт в Excel
	private: System::Windows::Forms::Button^ button2;       // Выйти
	private: System::Windows::Forms::DataGridView^ dataGridView1;

	private:
		System::ComponentModel::Container ^components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->labelTitle = (gcnew System::Windows::Forms::Label());
			this->labelUser = (gcnew System::Windows::Forms::Label());
			this->labelSection = (gcnew System::Windows::Forms::Label());
			this->labelSearch = (gcnew System::Windows::Forms::Label());
			this->comboBox1 = (gcnew System::Windows::Forms::ComboBox());
			this->textBoxSearch = (gcnew System::Windows::Forms::TextBox());
			this->buttonReset = (gcnew System::Windows::Forms::Button());
			this->buttonExcel = (gcnew System::Windows::Forms::Button());
			this->button2 = (gcnew System::Windows::Forms::Button());
			this->dataGridView1 = (gcnew System::Windows::Forms::DataGridView());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->BeginInit();
			this->SuspendLayout();
			//
			// labelTitle
			//
			this->labelTitle->AutoSize = true;
			this->labelTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 14, System::Drawing::FontStyle::Bold));
			this->labelTitle->Location = System::Drawing::Point(12, 12);
			this->labelTitle->Name = L"labelTitle";
			this->labelTitle->Text = L"Просмотр данных";
			//
			// labelUser
			//
			this->labelUser->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right));
			this->labelUser->AutoSize = true;
			this->labelUser->Location = System::Drawing::Point(690, 18);
			this->labelUser->Name = L"labelUser";
			this->labelUser->Text = L"Пользователь:";
			//
			// labelSection
			//
			this->labelSection->AutoSize = true;
			this->labelSection->Location = System::Drawing::Point(12, 52);
			this->labelSection->Name = L"labelSection";
			this->labelSection->Text = L"Раздел:";
			//
			// comboBox1
			//
			this->comboBox1->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->comboBox1->Location = System::Drawing::Point(70, 49);
			this->comboBox1->Name = L"comboBox1";
			this->comboBox1->Size = System::Drawing::Size(320, 21);
			this->comboBox1->TabIndex = 0;
			this->comboBox1->SelectedIndexChanged += gcnew System::EventHandler(this, &usermain::comboBox1_SelectedIndexChanged);
			//
			// labelSearch
			//
			this->labelSearch->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right));
			this->labelSearch->AutoSize = true;
			this->labelSearch->Location = System::Drawing::Point(540, 52);
			this->labelSearch->Name = L"labelSearch";
			this->labelSearch->Text = L"Поиск:";
			//
			// textBoxSearch
			//
			this->textBoxSearch->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right));
			this->textBoxSearch->Location = System::Drawing::Point(588, 49);
			this->textBoxSearch->Name = L"textBoxSearch";
			this->textBoxSearch->Size = System::Drawing::Size(180, 20);
			this->textBoxSearch->TabIndex = 1;
			this->textBoxSearch->TextChanged += gcnew System::EventHandler(this, &usermain::textBoxSearch_TextChanged);
			//
			// buttonReset
			//
			this->buttonReset->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right));
			this->buttonReset->Location = System::Drawing::Point(774, 48);
			this->buttonReset->Name = L"buttonReset";
			this->buttonReset->Size = System::Drawing::Size(104, 24);
			this->buttonReset->TabIndex = 2;
			this->buttonReset->Text = L"Сбросить поиск";
			this->buttonReset->UseVisualStyleBackColor = true;
			this->buttonReset->Click += gcnew System::EventHandler(this, &usermain::buttonReset_Click);
			//
			// dataGridView1
			//
			this->dataGridView1->AllowUserToAddRows = false;
			this->dataGridView1->AllowUserToDeleteRows = false;
			this->dataGridView1->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
				| System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right));
			this->dataGridView1->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::AllCells;
			this->dataGridView1->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dataGridView1->Location = System::Drawing::Point(12, 84);
			this->dataGridView1->Name = L"dataGridView1";
			this->dataGridView1->ReadOnly = true;
			this->dataGridView1->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dataGridView1->Size = System::Drawing::Size(866, 420);
			this->dataGridView1->TabIndex = 3;
			//
			// button2
			//
			this->button2->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Left));
			this->button2->Location = System::Drawing::Point(12, 514);
			this->button2->Name = L"button2";
			this->button2->Size = System::Drawing::Size(110, 28);
			this->button2->TabIndex = 5;
			this->button2->Text = L"Выйти";
			this->button2->UseVisualStyleBackColor = true;
			this->button2->Click += gcnew System::EventHandler(this, &usermain::button2_Click);
			//
			// buttonExcel
			//
			this->buttonExcel->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Left));
			this->buttonExcel->Location = System::Drawing::Point(132, 514);
			this->buttonExcel->Name = L"buttonExcel";
			this->buttonExcel->Size = System::Drawing::Size(160, 28);
			this->buttonExcel->TabIndex = 4;
			this->buttonExcel->Text = L"Экспорт в Excel";
			this->buttonExcel->UseVisualStyleBackColor = true;
			this->buttonExcel->Click += gcnew System::EventHandler(this, &usermain::buttonExcel_Click);
			//
			// usermain
			//
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(890, 554);
			this->Controls->Add(this->dataGridView1);
			this->Controls->Add(this->buttonExcel);
			this->Controls->Add(this->button2);
			this->Controls->Add(this->buttonReset);
			this->Controls->Add(this->textBoxSearch);
			this->Controls->Add(this->labelSearch);
			this->Controls->Add(this->comboBox1);
			this->Controls->Add(this->labelSection);
			this->Controls->Add(this->labelUser);
			this->Controls->Add(this->labelTitle);
			this->MinimumSize = System::Drawing::Size(640, 420);
			this->Name = L"usermain";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L"Просмотр данных - EventsManager";
			this->Load += gcnew System::EventHandler(this, &usermain::usermain_Load);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion
	private:
		DataTable^ fullTable; // загруженные данные текущего раздела (для фильтрации без повторного запроса)
		System::String^ ViewQuery(int index);
		System::Void LoadCurrentView();
		System::Void ApplyFilter();
		System::Void usermain_Load(System::Object^ sender, System::EventArgs^ e);
		System::Void comboBox1_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e);
		System::Void button2_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonReset_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void buttonExcel_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void textBoxSearch_TextChanged(System::Object^ sender, System::EventArgs^ e);
	};
}

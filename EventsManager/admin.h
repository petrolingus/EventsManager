#pragma once

#include "database.h"

namespace EventsManager {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace MySqlConnector;

	/// <summary>
	/// Панель администратора. На каждой вкладке: таблица (только чтение) + панель
	/// добавления/редактирования с кнопками Добавить / Сохранить / Удалить / Очистить.
	/// Панели редактирования строятся в коде (BuildEditors), сетки и вкладки - в дизайнере.
	/// </summary>
	public ref class admin : public System::Windows::Forms::Form
	{
	public:
		admin(void)
		{
			InitializeComponent();
			BuildEditors();
			ReloadEvents();
		}

		// Логин текущего администратора (передаётся из main после входа) - для защиты от самоудаления.
		property System::String^ CurrentUser;
		// Выставляется true при нажатии "Выйти": main вернётся к форме входа (смена пользователя).
		property bool LogoutRequested;

	protected:
		~admin()
		{
			if (components)
			{
				delete components;
			}
		}

	// --- контролы из дизайнера ---
	private: System::Windows::Forms::TabControl^ tabControl1;
	private: System::Windows::Forms::TabPage^ tabPage1;
	private: System::Windows::Forms::TabPage^ tabPage2;
	private: System::Windows::Forms::TabPage^ tabPage3;
	private: System::Windows::Forms::TabPage^ tabPage4;
	private: System::Windows::Forms::TabPage^ tabPage5;
	private: System::Windows::Forms::TabPage^ tabPage6;
	private: System::Windows::Forms::TabPage^ tabPage7;
	private: System::Windows::Forms::TabPage^ tabPage8;
	private: System::Windows::Forms::DataGridView^ dataGridView1;
	private: System::Windows::Forms::DataGridView^ dataGridView2;
	private: System::Windows::Forms::DataGridView^ dataGridView3;
	private: System::Windows::Forms::DataGridView^ dataGridView4;
	private: System::Windows::Forms::DataGridView^ dataGridView5;
	private: System::Windows::Forms::DataGridView^ dataGridView6;
	private: System::Windows::Forms::DataGridView^ dataGridView7;
	private: System::Windows::Forms::DataGridView^ dataGridView8;
	private: System::Windows::Forms::Button^ button22; // Выйти

	// --- поля панелей редактирования (создаются в BuildEditors) ---
	private: System::Windows::Forms::TextBox^ evName;            // Мероприятия
	private: System::Windows::Forms::DateTimePicker^ evDate;
	private: System::Windows::Forms::ComboBox^ evOrg;
	private: System::Windows::Forms::TextBox^ orgName;           // Организаторы
	private: System::Windows::Forms::TextBox^ orgContacts;
	private: System::Windows::Forms::TextBox^ partName;          // Участники
	private: System::Windows::Forms::TextBox^ partRole;
	private: System::Windows::Forms::TextBox^ stallName;         // Павильоны
	private: System::Windows::Forms::TextBox^ stallLoc;
	private: System::Windows::Forms::ComboBox^ stallEvent;
	private: System::Windows::Forms::TextBox^ volName;           // Волонтёры
	private: System::Windows::Forms::TextBox^ volDuties;
	private: System::Windows::Forms::ComboBox^ volEvent;
	private: System::Windows::Forms::TextBox^ supName;           // Материалы
	private: System::Windows::Forms::TextBox^ supQty;
	private: System::Windows::Forms::ComboBox^ supStall;
	private: System::Windows::Forms::TextBox^ usrLogin;          // Пользователи
	private: System::Windows::Forms::TextBox^ usrPass;
	private: System::Windows::Forms::TextBox^ usrFullName;
	private: System::Windows::Forms::TextBox^ usrEmail;
	private: System::Windows::Forms::ComboBox^ usrRole;
	private: System::Windows::Forms::ComboBox^ epEvent;       // Участия: мероприятие
	private: System::Windows::Forms::ComboBox^ epParticipant; // Участия: участник

	private:
		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->tabControl1 = (gcnew System::Windows::Forms::TabControl());
			this->tabPage1 = (gcnew System::Windows::Forms::TabPage());
			this->tabPage2 = (gcnew System::Windows::Forms::TabPage());
			this->tabPage3 = (gcnew System::Windows::Forms::TabPage());
			this->tabPage4 = (gcnew System::Windows::Forms::TabPage());
			this->tabPage5 = (gcnew System::Windows::Forms::TabPage());
			this->tabPage6 = (gcnew System::Windows::Forms::TabPage());
			this->tabPage7 = (gcnew System::Windows::Forms::TabPage());
			this->dataGridView1 = (gcnew System::Windows::Forms::DataGridView());
			this->dataGridView2 = (gcnew System::Windows::Forms::DataGridView());
			this->dataGridView3 = (gcnew System::Windows::Forms::DataGridView());
			this->dataGridView4 = (gcnew System::Windows::Forms::DataGridView());
			this->dataGridView5 = (gcnew System::Windows::Forms::DataGridView());
			this->dataGridView6 = (gcnew System::Windows::Forms::DataGridView());
			this->dataGridView7 = (gcnew System::Windows::Forms::DataGridView());
			this->tabPage8 = (gcnew System::Windows::Forms::TabPage());
			this->dataGridView8 = (gcnew System::Windows::Forms::DataGridView());
			this->button22 = (gcnew System::Windows::Forms::Button());
			this->tabControl1->SuspendLayout();
			this->tabPage1->SuspendLayout();
			this->tabPage2->SuspendLayout();
			this->tabPage3->SuspendLayout();
			this->tabPage4->SuspendLayout();
			this->tabPage5->SuspendLayout();
			this->tabPage6->SuspendLayout();
			this->tabPage7->SuspendLayout();
			this->tabPage8->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView2))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView3))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView4))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView5))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView6))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView7))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView8))->BeginInit();
			this->SuspendLayout();
			//
			// tabControl1
			//
			this->tabControl1->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
				| System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right));
			this->tabControl1->Controls->Add(this->tabPage1); // Мероприятия
			this->tabControl1->Controls->Add(this->tabPage2); // Организаторы
			this->tabControl1->Controls->Add(this->tabPage3); // Участники
			this->tabControl1->Controls->Add(this->tabPage8); // Участия
			this->tabControl1->Controls->Add(this->tabPage5); // Волонтёры
			this->tabControl1->Controls->Add(this->tabPage4); // Павильоны
			this->tabControl1->Controls->Add(this->tabPage6); // Материалы
			this->tabControl1->Controls->Add(this->tabPage7); // Пользователи
			this->tabControl1->Location = System::Drawing::Point(12, 12);
			this->tabControl1->Name = L"tabControl1";
			this->tabControl1->SelectedIndex = 0;
			this->tabControl1->Size = System::Drawing::Size(1076, 478);
			this->tabControl1->TabIndex = 0;
			this->tabControl1->SelectedIndexChanged += gcnew System::EventHandler(this, &admin::tabControl1_SelectedIndexChanged);
			//
			// tabPages
			//
			this->SetupTabPage(this->tabPage1, this->dataGridView1, L"tabPage1", L"Мероприятия", 0);
			this->SetupTabPage(this->tabPage2, this->dataGridView2, L"tabPage2", L"Организаторы", 1);
			this->SetupTabPage(this->tabPage3, this->dataGridView3, L"tabPage3", L"Участники", 2);
			this->SetupTabPage(this->tabPage4, this->dataGridView4, L"tabPage4", L"Павильоны", 3);
			this->SetupTabPage(this->tabPage5, this->dataGridView5, L"tabPage5", L"Волонтёры", 4);
			this->SetupTabPage(this->tabPage6, this->dataGridView6, L"tabPage6", L"Материалы", 5);
			this->SetupTabPage(this->tabPage7, this->dataGridView7, L"tabPage7", L"Пользователи", 6);
			this->SetupTabPage(this->tabPage8, this->dataGridView8, L"tabPage8", L"Участия", 7);
			//
			// button22 - Выйти
			//
			this->button22->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Left));
			this->button22->Location = System::Drawing::Point(12, 500);
			this->button22->Name = L"button22";
			this->button22->Size = System::Drawing::Size(110, 28);
			this->button22->Text = L"Выйти";
			this->button22->UseVisualStyleBackColor = true;
			this->button22->Click += gcnew System::EventHandler(this, &admin::button22_Click);
			//
			// admin
			//
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(1100, 540);
			this->Controls->Add(this->button22);
			this->Controls->Add(this->tabControl1);
			this->MinimumSize = System::Drawing::Size(820, 480);
			this->Name = L"admin";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L"Панель администратора - EventsManager";
			this->tabControl1->ResumeLayout(false);
			this->tabPage1->ResumeLayout(false);
			this->tabPage2->ResumeLayout(false);
			this->tabPage3->ResumeLayout(false);
			this->tabPage4->ResumeLayout(false);
			this->tabPage5->ResumeLayout(false);
			this->tabPage6->ResumeLayout(false);
			this->tabPage7->ResumeLayout(false);
			this->tabPage8->ResumeLayout(false);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView2))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView3))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView4))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView5))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView6))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView7))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView8))->EndInit();
			this->ResumeLayout(false);
		}

		// Общая настройка вкладки и её сетки (грид только для чтения, на всю ширину).
		System::Void SetupTabPage(System::Windows::Forms::TabPage^ page, System::Windows::Forms::DataGridView^ grid,
			System::String^ name, System::String^ text, int index)
		{
			page->Controls->Add(grid);
			page->Location = System::Drawing::Point(4, 22);
			page->Name = name;
			page->Padding = System::Windows::Forms::Padding(3);
			page->Size = System::Drawing::Size(1068, 452);
			page->TabIndex = index;
			page->Text = text;
			page->UseVisualStyleBackColor = true;

			grid->AllowUserToAddRows = false;
			grid->AllowUserToDeleteRows = false;
			grid->ReadOnly = true;
			grid->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left)
				| System::Windows::Forms::AnchorStyles::Right));
			grid->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			grid->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::AllCells; // колонки по содержимому - текст не обрезается
			grid->Location = System::Drawing::Point(6, 6);
			grid->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			grid->Size = System::Drawing::Size(1056, 228);
			grid->TabIndex = 0;
		}
#pragma endregion

	private:
		// --- хелперы построения панели редактирования (admin.cpp) ---
		System::Void BuildEditors();
		System::Windows::Forms::Label^ MakeHeader(System::Windows::Forms::Control^ parent, System::String^ text);
		System::Windows::Forms::Label^ MakeLabel(System::Windows::Forms::Control^ parent, System::String^ text, int x, int y);
		System::Windows::Forms::TextBox^ MakeText(System::Windows::Forms::Control^ parent, int x, int y, int w);
		System::Windows::Forms::ComboBox^ MakeCombo(System::Windows::Forms::Control^ parent, int x, int y, int w);
		System::Windows::Forms::Button^ MakeButton(System::Windows::Forms::Control^ parent, System::String^ text, int x, int y, int w);

		// --- общие операции с БД ---
		System::Void LoadGrid(System::Windows::Forms::DataGridView^ grid, System::String^ sql);
		System::Void FillCombo(System::Windows::Forms::ComboBox^ cb, System::String^ sql, System::String^ display, System::String^ valueMember);
		bool RunNonQuery(MySqlConnector::MySqlCommand^ cmd); // true при успехе; сообщения об ошибках внутри
		int CountAdmins(); // число пользователей с ролью admin (для защиты последнего админа)
		System::Void HideColumn(System::Windows::Forms::DataGridView^ grid, System::String^ col); // скрыть служебную колонку (FK id)
		System::Void ReloadEvents();
		System::Void ReloadOrganizers();
		System::Void ReloadParticipants();
		System::Void ReloadStalls();
		System::Void ReloadVolunteers();
		System::Void ReloadSupplies();
		System::Void ReloadUsers();
		System::Void ReloadEp();
		System::String^ CellText(System::Windows::Forms::DataGridViewRow^ row, System::String^ col);

		// --- обработчики ---
		System::Void tabControl1_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e);
		System::Void button22_Click(System::Object^ sender, System::EventArgs^ e);
		// Мероприятия
		System::Void EventsAdd(System::Object^ sender, System::EventArgs^ e);
		System::Void EventsSave(System::Object^ sender, System::EventArgs^ e);
		System::Void EventsDelete(System::Object^ sender, System::EventArgs^ e);
		System::Void EventsClear(System::Object^ sender, System::EventArgs^ e);
		System::Void EventsSel(System::Object^ sender, System::EventArgs^ e);
		// Организаторы
		System::Void OrgAdd(System::Object^ sender, System::EventArgs^ e);
		System::Void OrgSave(System::Object^ sender, System::EventArgs^ e);
		System::Void OrgDelete(System::Object^ sender, System::EventArgs^ e);
		System::Void OrgClear(System::Object^ sender, System::EventArgs^ e);
		System::Void OrgSel(System::Object^ sender, System::EventArgs^ e);
		// Участники
		System::Void PartAdd(System::Object^ sender, System::EventArgs^ e);
		System::Void PartSave(System::Object^ sender, System::EventArgs^ e);
		System::Void PartDelete(System::Object^ sender, System::EventArgs^ e);
		System::Void PartClear(System::Object^ sender, System::EventArgs^ e);
		System::Void PartSel(System::Object^ sender, System::EventArgs^ e);
		// Павильоны
		System::Void StallAdd(System::Object^ sender, System::EventArgs^ e);
		System::Void StallSave(System::Object^ sender, System::EventArgs^ e);
		System::Void StallDelete(System::Object^ sender, System::EventArgs^ e);
		System::Void StallClear(System::Object^ sender, System::EventArgs^ e);
		System::Void StallSel(System::Object^ sender, System::EventArgs^ e);
		// Волонтёры
		System::Void VolAdd(System::Object^ sender, System::EventArgs^ e);
		System::Void VolSave(System::Object^ sender, System::EventArgs^ e);
		System::Void VolDelete(System::Object^ sender, System::EventArgs^ e);
		System::Void VolClear(System::Object^ sender, System::EventArgs^ e);
		System::Void VolSel(System::Object^ sender, System::EventArgs^ e);
		// Материалы
		System::Void SupAdd(System::Object^ sender, System::EventArgs^ e);
		System::Void SupSave(System::Object^ sender, System::EventArgs^ e);
		System::Void SupDelete(System::Object^ sender, System::EventArgs^ e);
		System::Void SupClear(System::Object^ sender, System::EventArgs^ e);
		System::Void SupSel(System::Object^ sender, System::EventArgs^ e);
		// Пользователи
		System::Void UserAdd(System::Object^ sender, System::EventArgs^ e);
		System::Void UserSave(System::Object^ sender, System::EventArgs^ e);
		System::Void UserDelete(System::Object^ sender, System::EventArgs^ e);
		System::Void UserClear(System::Object^ sender, System::EventArgs^ e);
		System::Void UserSel(System::Object^ sender, System::EventArgs^ e);
		// Участия (EventParticipants) - связь многие-ко-многим мероприятие<->участник
		System::Void EpAdd(System::Object^ sender, System::EventArgs^ e);
		System::Void EpDelete(System::Object^ sender, System::EventArgs^ e);
		System::Void EpClear(System::Object^ sender, System::EventArgs^ e);
		System::Void EpSel(System::Object^ sender, System::EventArgs^ e);
	};
}

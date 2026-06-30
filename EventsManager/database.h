#pragma once

namespace EventsManager {

	using namespace System;

	// Единая строка подключения к БД events_db для всего приложения.
	// inline - чтобы заголовок можно было включать в нескольких .cpp без конфликта компоновки.
	inline System::String^ GetConnectionString()
	{
		return "Server=localhost; Database=events_db; User ID=root; Password=prikol123; Charset=utf8mb4;";
	}
}

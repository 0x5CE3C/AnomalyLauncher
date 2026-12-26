#include "main.h"
#include <windows.h>
#include <TlHelp32.h>
#include <iostream>
#include <string>
#include <psapi.h>

static bool func_nnabler_init = true;

void sleep(int ms) {
	std::this_thread::sleep_for(std::chrono::milliseconds(ms));
};

void GetListFiles(std::string path)
{	
	for (/*const auto& file*/ const std::filesystem::directory_entry &file: filesystem::directory_iterator(path))
	{
		if (filesystem::is_directory(file))
		{			
			sn->con.AddLog("[Сканер] > %s\\", file.path().string());		
			Log("[Сканер] > %s\\", file.path().string());
		}
		else
		{								
			sn->con.AddLog("[Сканер] > %s", file.path().string());			
			Log("[Сканер] > %s", file.path().string());
		}
	}	
};

//void GetListFiles(std::string path)
//{	
//	for (/*const auto& file*/ const std::filesystem::directory_entry &file: filesystem::recursive_directory_iterator(path))
//	{
//		if (filesystem::is_directory(file))
//		{			
//			sn->con.AddLog(u8"[Сканер] > %s\\", file.path().string());			
//		}
//		else
//		{								
//			sn->con.AddLog(u8"[Сканер] > %s", file.path().string());			
//		}
//	}	
//};

void GetListDirs(std::string path)
{
	for (/*const auto& file*/ const std::filesystem::directory_entry& file : filesystem::directory_iterator(path))
	{
		if (filesystem::is_directory(file))
		{
			sn->con.AddLog(u8"[DirsParser] > %s", file.path().string());
			Log("%s", file.path().string());
		}
	}
};



using std::string;
string getFileNameWithExtension(const string& s) {
	char sep = '/';
#ifdef _WIN32
	sep = '\\';
#endif
	size_t i = s.rfind(sep, s.length());
	if (i != string::npos)
	{
		string filename = s.substr(i + 1, s.length() - i);
		string rawname = filename.substr(0, s.length());
		return(rawname);
	}
	return("");
}
string getFileNameWithoutExtension(const string& s) {
	char sep = '/';
#ifdef _WIN32
	sep = '\\';
#endif
	size_t i = s.rfind(sep, s.length());
	if (i != string::npos)
	{
		string filename = s.substr(i + 1, s.length() - i);
		size_t lastindex = filename.find_last_of(".");
		string rawname = filename.substr(0, lastindex);
		return(rawname);
	}
	return("");
}

bool iszip(const string &filename) 
{
	std::string fext = my_strdup(filename.c_str());
	if (fext.substr(fext.find_last_of(".") + 1) == "zip")
	{
		return true;
	}
	else
	{
		return false;
	}
};

std::string GetParentProcessName()
{
	// Получаем идентификатор текущего процесса
	DWORD pID = GetCurrentProcessId();
	HANDLE hProcessSnap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
	PROCESSENTRY32 pe32;

	pe32.dwSize = sizeof(PROCESSENTRY32);

	// Получаем информацию о первом процессе
	if (Process32First(hProcessSnap, &pe32))
	{
		do
		{
			// Находим процесс, идентификатор которого равен текущему процессу
			if (pe32.th32ProcessID == pID)
			{
				// Открываем родительский процесс
				HANDLE hParentProcess = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, pe32.th32ParentProcessID);
				if (hParentProcess)
				{
					TCHAR parentProcessName[MAX_PATH];
					// Получаем имя родительского процесса
					GetModuleFileNameEx(hParentProcess, NULL, parentProcessName, sizeof(parentProcessName) / sizeof(TCHAR));
					CloseHandle(hParentProcess); // Закрываем дескриптор родительского процесса
					CloseHandle(hProcessSnap); // Закрываем дескриптор снимка

					std::string processname = parentProcessName;

					char sep = '/';
#ifdef _WIN32
					sep = '\\';
#endif
					size_t i = processname.rfind(sep, processname.length());
					if (i != string::npos)
					{
						string filename = processname.substr(i + 1, processname.length() - i);
						string rawname = filename.substr(0, processname.length());
						return(rawname);
					}
					//return std::string(parentProcessName); // Возвращаем имя родительского процесса
				}
			}
		} while (Process32Next(hProcessSnap, &pe32)); // Переходим к следующему процессу
	}

	CloseHandle(hProcessSnap); // Закрываем дескриптор снимка, если не удалось найти процесс
	return "Parent process not found"; // Если родительский процесс не найден
}

void FileOperation(int FileOpType, std::string filename, std::string path, std::string renamedfilename)
{
	Log("%d, %s, %s", FileOpType, filename.c_str(), path.c_str());
	switch (FileOpType)
	{
		case FileOperations::FILEOP_FILE_MOVE:
		{
			if (filename.empty() || path.empty()) { return; }

			fsm->MoveTo(filename.c_str(), path.c_str());
			fileop_move = true;
			break;
		}
		case FileOperations::FILEOP_FILE_REMOVE:
		{
			if (filename.empty() || path.empty() || renamedfilename.empty()) { return; }

			fsm->FileDelete(filename.c_str());
			fileop_remove = true;
			break;
		}
		case FileOperations::FILEOP_FILE_RENAME:
		{
			if (filename.empty() || path.empty() || renamedfilename.empty()) { return; }

			fsm->RenameFile(filename.c_str(), renamedfilename.c_str());
			fileop_rename = true;
			break;
		}
		case FileOperations::FILEOP_DIR_MOVE:
		{
			if (filename.empty() || path.empty() || renamedfilename.empty()) { return; }

			fsm->MoveTo(filename.c_str(), path.c_str());
			dirop_move = true;
			break;
		}
		case FileOperations::FILEOP_DIR_REMOVE:
		{
			if (filename.empty() || path.empty() || renamedfilename.empty()) { return; }

			fsm->DeleteFolderWithFiles(path.c_str());
			dirop_remove = true;
			break;
		}
		case FileOperations::FILEOP_DIR_RENAME:
		{
			if (filename.empty() || path.empty() || renamedfilename.empty()) { return; }
			fsm->RenameFile(filename.c_str(), renamedfilename.c_str());
			dirop_rename = true;
			break;
		}
		
	}	
};

const char* cmdLine = "DISM.exe /Online /Get-Features";

bool RunDismGetFeatures(std::vector<std::string>& outputLines) {
	// Устанавливаем кодировку вывода консоли на CP1251 (Windows-1251) для кириллицы
	//SetConsoleOutputCP(1251);
	//SetConsoleCP(1251);  // Устанавливаем кодовую страницу ввода тоже

	SECURITY_ATTRIBUTES sa;
	sa.nLength = sizeof(SECURITY_ATTRIBUTES);
	sa.bInheritHandle = TRUE;
	sa.lpSecurityDescriptor = NULL;

	HANDLE hReadPipe, hWritePipe;
	if (!CreatePipe(&hReadPipe, &hWritePipe, &sa, 0)) {
		throw std::runtime_error("CreatePipe failed");
	}
	SetHandleInformation(hReadPipe, HANDLE_FLAG_INHERIT, 0);

	STARTUPINFO si;
	PROCESS_INFORMATION pi;
	ZeroMemory(&si, sizeof(si));
	si.cb = sizeof(si);
	si.hStdOutput = hWritePipe;
	si.hStdError = hWritePipe;
	si.dwFlags |= STARTF_USESTDHANDLES | STARTF_USESHOWWINDOW;
	si.wShowWindow = SW_HIDE;

	// Подготавливаем команду в изменяемом буфере
	std::string cmdStr = cmdLine;
	std::vector<char> cmdLine(cmdStr.c_str(), cmdStr.c_str() + cmdStr.size() + 1);

	if (!CreateProcessA(
		NULL,
		cmdStr.data(),
		NULL, NULL, TRUE, 0, NULL, NULL, &si, &pi
	)) {
		CloseHandle(hReadPipe);
		CloseHandle(hWritePipe);
		return false;
	}

	CloseHandle(hWritePipe);

	std::string result;
	char buffer[512];//4096
	DWORD bytesRead;

	while (ReadFile(hReadPipe, buffer, sizeof(buffer) - 1, &bytesRead, NULL) && bytesRead > 0) {
		buffer[bytesRead] = '\0';
		for (DWORD i = 0; i < bytesRead; ++i) {
			if (buffer[i] == '\r') continue; // Пропускаем CR
			if (buffer[i] == '\n') {				
				std::string cp1251_str = cp866_to_cp1251(buffer);
				//sn->con.AddLog("%s", cp1251_str.c_str());
				outputLines.push_back(cp1251_str);
				cp1251_str.clear();
			}
			else {
				result += buffer[i];
			}
		}		
	}

	WaitForSingleObject(pi.hProcess, INFINITE);
	CloseHandle(pi.hProcess);
	CloseHandle(pi.hThread);
	CloseHandle(hReadPipe);

	return true;
}



//#include <windows.h>
#include <wbemidl.h>
#include <comdef.h>
#pragma comment(lib, "wbemuuid.lib")

// Возвращает true, если статус успешно получен; результат записывает в isEnabled
bool GetDirectPlayStatus(bool& isEnabled)
{
	isEnabled = false;

	// Безопасная инициализация COM для текущего потока (учитываем, если ImGui/DirectX уже вызвали CoInitializeEx)
	HRESULT hrInit = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
	bool shouldUninit = SUCCEEDED(hrInit);
	if (FAILED(hrInit) && hrInit != RPC_E_CHANGED_MODE) {
		return false;
	}

	IWbemLocator* pLoc = nullptr;
	HRESULT hr = CoCreateInstance(
		CLSID_WbemLocator,
		nullptr,
		CLSCTX_INPROC_SERVER,
		IID_IWbemLocator,
		reinterpret_cast<LPVOID*>(&pLoc)
	);

	if (FAILED(hr) || !pLoc) {
		if (shouldUninit) CoUninitialize();
		return false;
	}

	IWbemServices* pSvc = nullptr;
	hr = pLoc->ConnectServer(
		_bstr_t(L"ROOT\\CIMV2"),
		nullptr, nullptr, nullptr, 0, nullptr, nullptr,
		&pSvc
	);

	if (FAILED(hr) || !pSvc) {
		pLoc->Release();
		if (shouldUninit) CoUninitialize();
		return false;
	}

	CoSetProxyBlanket(
		pSvc,
		RPC_C_AUTHN_WINNT,
		RPC_C_AUTHZ_NONE,
		nullptr,
		RPC_C_AUTHN_LEVEL_CALL,
		RPC_C_IMP_LEVEL_IMPERSONATE,
		nullptr,
		EOAC_NONE
	);

	IEnumWbemClassObject* pEnumerator = nullptr;
	hr = pSvc->ExecQuery(
		_bstr_t(L"WQL"),
		_bstr_t(L"SELECT InstallState FROM Win32_OptionalFeature WHERE Name = 'DirectPlay'"),
		WBEM_FLAG_FORWARD_ONLY | WBEM_FLAG_RETURN_IMMEDIATELY,
		nullptr,
		&pEnumerator
	);

	bool found = false;
	if (SUCCEEDED(hr) && pEnumerator) {
		IWbemClassObject* pclsObj = nullptr;
		ULONG uReturn = 0;

		if (pEnumerator->Next(WBEM_INFINITE, 1, &pclsObj, &uReturn) == S_OK && uReturn > 0) {
			VARIANT vtProp;
			VariantInit(&vtProp);

			if (SUCCEEDED(pclsObj->Get(L"InstallState", 0, &vtProp, nullptr, nullptr))) {
				// 1 = Enabled (Включен), 2 = Disabled (Отключен), 3 = Absent (Отсутствует)
				if (vtProp.vt == VT_I4 || vtProp.vt == VT_UI4) {
					isEnabled = (vtProp.lVal == 1);
					found = true;
				}
			}
			VariantClear(&vtProp);
			pclsObj->Release();
		}
		pEnumerator->Release();
	}

	pSvc->Release();
	pLoc->Release();
	if (shouldUninit) CoUninitialize();

	return found;
}


#include <atomic>

bool directPlayEnabled = false;
bool directPlayChecked = false;
std::atomic<bool> directPlayChecking{ false };
std::atomic<bool> directPlayEnabling{ false };

void CheckDirectPlayStatus()
{
	if (directPlayChecked || directPlayChecking.exchange(true))
		return;

	auto thw = ThreadWrapper::create();
	thw->beginThread([]() {
		bool status = false;
		if (GetDirectPlayStatus(status)) {
			directPlayEnabled = status;
		}
		else {
			directPlayEnabled = false;
		}
		// Сначала записываем результат (directPlayEnabled), и только потом ставим флаг готовности!
		std::atomic_thread_fence(std::memory_order_release);
		directPlayChecked = true;
		directPlayChecking.store(false, std::memory_order_release);
		});
	thw->detachAll();
}


// C:\Games\AnomalyLauncher - возвращает путь к папке лаунчера
std::string GetBaseDir() {
	return GetExePath(); 
}


std::string GetDownloadDir() {
	std::string base = GetBaseDir();
	std::string dir = base + "\\downloads";
	std::error_code ec;
	if (!std::filesystem::exists(dir)) {
		std::filesystem::create_directories(dir, ec);
		if (ec) {
			// Если не смогли создать downloads — fallback на base
			Log("[Init] Не удалось создать downloads, используем базовую папку: %s", ec.message().c_str());
			return base;
		}
	}
	return dir;
}


//Очистка от мусора
int CleanupPartFiles(const std::string& dir) {
	fs::path baseDir = fs::path(dir);
	if (!fs::exists(baseDir) || !fs::is_directory(baseDir)) {
		Log("[Cleanup] Каталог не найден: %s", dir.c_str());
		return -1;
	}

	int count = 0;
	try {
		for (const auto& entry : fs::directory_iterator(baseDir)) {
			if (!entry.is_regular_file()) continue;

			auto ext = entry.path().extension().string();
			if (ext == ".part") {
				std::error_code ec;
				fs::remove(entry.path(), ec);
				if (!ec) {
					++count;
					Log("[Cleanup] Удален .part: %s", entry.path().string().c_str());
				}
				else {
					Log("[Cleanup] Не удалось удалить: %s, причина: %s",
						entry.path().string().c_str(),
						ec.message().c_str());
				}
			}
		}
	}
	catch (const fs::filesystem_error& e) {
		Log("[Cleanup] Ошибка при сканировании каталога: %s", e.what());
		return -1;
	}
	catch (...) {
		Log("[Cleanup] Неожиданная ошибка при очистке мусора");
		return -1;
	}

	return count;
}


bool g_bBassAvailable = false;

// Универсальная проверка: файл существует, он строго x64 и содержит нужный экспорт
bool IsDllValidX64(const std::string& path, const char* exportName)
{
	if (!fsm->FileExist(path.c_str()))
		return false;

	HMODULE hTest = LoadLibraryExA(path.c_str(), NULL, DONT_RESOLVE_DLL_REFERENCES);
	if (!hTest)
		return false;

	// Проверяем заголовок PE на разрядность x64
	PIMAGE_DOS_HEADER dosHeader = (PIMAGE_DOS_HEADER)hTest;
	PIMAGE_NT_HEADERS ntHeaders = (PIMAGE_NT_HEADERS)((BYTE*)hTest + dosHeader->e_lfanew);
	bool isX64 = (ntHeaders->FileHeader.Machine == IMAGE_FILE_MACHINE_AMD64);

	// Для bass_ssl.dll exportName можно передать nullptr (у неё нет BASSplugin)
	bool hasExport = (exportName == nullptr) || (GetProcAddress(hTest, exportName) != nullptr);
	FreeLibrary(hTest);

	return (isX64 && hasExport);
}

// Распаковка одного файла из ресурсов при отсутствии или повреждении
bool EnsureResourceDll(const std::string& fileName, int resId, const char* resType, const char* exportName, bool isCritical)
{
	std::string fullPath = GetExePath() + "\\" + fileName;

	if (!IsDllValidX64(fullPath, exportName))
	{
		sn->con.AddLog("[Аудио модуль]:{FF0000} %s отсутствует или не x64, восстановление из памяти...", fileName.c_str());

		if (fsm->FileExist(fullPath.c_str()))
		{
			DeleteFileA(fullPath.c_str());
		}

		ExtractRes(resId, resType, fullPath.c_str());

		if (!IsDllValidX64(fullPath, exportName))
		{
			sn->con.AddLog("[Аудио модуль]:{FF0000} Не удалось восстановить %s!", fileName.c_str());
			return !isCritical; // Если критична (bass.dll) — вернет false, если плагин — не уронит звук целиком
		}

		sn->con.AddLog("[Аудио модуль]:{00BB00} %s успешно восстановлен!", fileName.c_str());
	}

	return true;
}

bool CheckAllBassFiles()
{
	// 1. Основная библиотека (критична)
	if (!EnsureResourceDll("bass.dll", IDR_BASS_DLL2, "BASS_DLL", "BASS_Init", true))
		return false;

	// 2. Плагины из ресурсов (не критичны для базового MP3, но нужны для AAC/HTTPS/HLS)
	EnsureResourceDll("bass_aac.dll", IDR_BASS_PLUGIN1, "BASS_PLUGIN", "BASSplugin", false);
	EnsureResourceDll("bass_ssl.dll", IDR_BASS_PLUGIN2, "BASS_PLUGIN", nullptr, false);
	EnsureResourceDll("basshls.dll", IDR_BASS_PLUGIN3, "BASS_PLUGIN", "BASSplugin", false);

	return true;
}

bool SafeBassInit()
{
	__try
	{
		return BASS_Init(-1, 44100, 0, 0, NULL) != FALSE;
	}
	__except (EXCEPTION_EXECUTE_HANDLER)
	{
		return false;
	}
}

void InitAudioSystem()
{
	if (CheckAllBassFiles())
	{
		if (SafeBassInit())
		{
			std::string exeDir = GetExePath();

			// Подключаем плагины форматов строго ПОСЛЕ BASS_Init
			// (bass_ssl.dll подхватывается ядром BASS автоматически из папки рядом с bass.dll)
			BASS_PluginLoad((exeDir + "\\bass_aac.dll").c_str(), 0);
			BASS_PluginLoad((exeDir + "\\basshls.dll").c_str(), 0);

			// Настраиваем быстрый старт онлайн-радио (0.5–1 сек вместо 5–10 сек)
			BASS_SetConfig(BASS_CONFIG_NET_BUFFER, 1500);
			BASS_SetConfig(BASS_CONFIG_NET_PREBUF, 25);
			BASS_SetConfig(BASS_CONFIG_NET_TIMEOUT, 4000);
			BASS_SetConfig(BASS_CONFIG_NET_PLAYLIST, 1);

			g_bBassAvailable = true;
			sn->con.AddLog("[Аудио модуль]:{FFFF00} Инициализация x64 и плагинов завершена.");
		}
		else
		{
			sn->con.AddLog("[Аудио модуль]:{FF0000} Ошибка инициализации аудиоустройства (BASS_Init).");
		}
	}
}

// Вызывать при закрытии лаунчера, чтобы избежать краша при выгрузке x64 DLL
void ShutdownAudioSystem()
{
	if (!g_bBassAvailable)
		return;

	if (sn) {
		sn->my_radio.enabled = false;
		sn->my_radio.active = 0;
	}

	BASS_SetConfig(BASS_CONFIG_NET_TIMEOUT, 300);

	if (g_hRadioStream)
	{
		BASS_ChannelStop(g_hRadioStream);
		BASS_StreamFree(g_hRadioStream);
		g_hRadioStream = 0;
	}

	BASS_PluginFree(0);
	BASS_Free();
	g_bBassAvailable = false;
}
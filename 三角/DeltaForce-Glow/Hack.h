#pragma once
class C_Hack
{
public:

	static void hkPostRender(void* GameViewport, UCanvas* Canvas)
	{
		C_Entity::UpData();

		return Utils::FastCall<void>(RenderHook.GetOriginal<void*>(95), GameViewport, Canvas);
	}

	static int FindOffset(const wchar_t* Class, const char* varName) {

		auto CurrentObject = (UStruct*)UObject::FindObject(Class);
		if (IsBadPtr(CurrentObject)) return NULL;

		for (auto Property = CurrentObject->ChildProperties; !IsBadPtr(Property); Property = Property->Next) {

			auto Offset = Property->Offset;
			if (Offset > 0 && Offset < 0xFFFF) {
				if (strcmp(Property->Name.GetName().c_str(), varName) == 0) {
					return Offset;
				}
			}
		}
		return NULL;
	}
	
	static void InitOffsets() {

		Offsets::StaticFindObject = 0x14AE8C310;
		DeBug(("StaticFindObject:0x%llX\n"), Offsets::StaticFindObject);

		Offsets::GetName = 0x14AB2CA30;
		DeBug(("GetName:0x%llX\n"), Offsets::GetName);

		Offsets::FreeFunc = 0x14A9F0B90;
		DeBug(("FreeFunc:0x%llX\n"), Offsets::FreeFunc);

		Offsets::GEngine = 0x153A3D2A8;
		DeBug(("GEngine:0x%llX\n"), Offsets::GEngine);
		//一般就上面几个需要更新 那个啥世界地址啥的不需要么 不用那玩意 下面偏移都是无视更新的 ok懂了
		Offsets::GameViewport = FindOffset((L"Engine.Engine"), ("GameViewport"));
		DeBug(("GameViewport:0x%X\n"), Offsets::GameViewport);

		Offsets::World = FindOffset((L"Engine.GameViewportClient"), ("World"));
		DeBug(("World:0x%X\n"), Offsets::World);

		Offsets::Levels = FindOffset((L"Engine.World"), ("Levels"));
		DeBug(("Levels:0x%X\n"), Offsets::Levels);

		Offsets::GameState = FindOffset((L"Engine.World"), ("GameState"));
		DeBug(("GameState:0x%X\n"), Offsets::GameState);

		Offsets::DFMGamePlayerMode = FindOffset((L"DFMGameplay.DFMGameState"), ("DFMGamePlayerMode"));
		DeBug(("DFMGamePlayerMode:0x%X\n"), Offsets::DFMGamePlayerMode);

		Offsets::PlayerController = FindOffset((L"Engine.Player"), ("PlayerController"));
		DeBug(("PlayerController:0x%X\n"), Offsets::PlayerController);

		Offsets::PlayerCameraManager = FindOffset((L"Engine.PlayerController"), ("PlayerCameraManager"));
		DeBug(("PlayerCameraManager:0x%X\n"), Offsets::PlayerCameraManager);

		Offsets::PlayerState = FindOffset((L"Engine.Pawn"), ("PlayerState"));
		DeBug(("PlayerState:0x%X\n"), Offsets::PlayerState);

		Offsets::PlayerNamePrivate = FindOffset((L"Engine.PlayerState"), ("PlayerNamePrivate"));
		DeBug(("PlayerNamePrivate:0x%X\n"), Offsets::PlayerNamePrivate);

		Offsets::RootComponent = FindOffset((L"Engine.Actor"), ("RootComponent"));
		DeBug(("RootComponent:0x%X\n"), Offsets::RootComponent);
		
		Offsets::DFMOutLineEffectComponent = FindOffset((L"DFMGameplay.DFMCharacter"), ("DFMOutLineEffectComponent"));
		DeBug(("DFMOutLineEffectComponent:0x%X\n"), Offsets::DFMOutLineEffectComponent);

		GameData::BlueprintFunctionLibrary[(int)BlueprintType::GameplayStatics] = (UBlueprintFunctionLibrary*)UObject::FindObject((L"Engine.GameplayStatics"));
		DeBug(("BlueprintFunctionLibrary->%llX\n"), GameData::BlueprintFunctionLibrary[(int)BlueprintType::GameplayStatics]);

		GameData::BlueprintFunctionLibrary[(int)BlueprintType::KismetTextLibrary] = (UBlueprintFunctionLibrary*)UObject::FindObject((L"Engine.KismetTextLibrary"));
		DeBug(("BlueprintFunctionLibrary->%llX\n"), GameData::BlueprintFunctionLibrary[(int)BlueprintType::KismetTextLibrary]);

		GameData::BlueprintFunctionLibrary[(int)BlueprintType::KismetStringLibrary] = (UBlueprintFunctionLibrary*)UObject::FindObject((L"Engine.KismetStringLibrary"));
		DeBug(("BlueprintFunctionLibrary->%llX\n"), GameData::BlueprintFunctionLibrary[(int)BlueprintType::KismetStringLibrary]);

		GameData::BlueprintFunctionLibrary[(int)BlueprintType::GameplayBlueprintHelper] = (UBlueprintFunctionLibrary*)UObject::FindObject((L"GPGameplay.GameplayBlueprintHelper"));
		DeBug(("BlueprintFunctionLibrary->%llX\n"), GameData::BlueprintFunctionLibrary[(int)BlueprintType::GameplayBlueprintHelper]);

		GameData::BlueprintFunctionLibrary[(int)BlueprintType::GPScalabilityBlueprintTools] = (UBlueprintFunctionLibrary*)UObject::FindObject((L"GPSettings.GPScalabilityBlueprintTools"));
		DeBug(("BlueprintFunctionLibrary->%llX\n"), GameData::BlueprintFunctionLibrary[(int)BlueprintType::GPScalabilityBlueprintTools]);

		GameData::BlueprintFunctionLibrary[(int)BlueprintType::KismetSystemLibrary] = (UBlueprintFunctionLibrary*)UObject::FindObject((L"Engine.KismetSystemLibrary"));
		DeBug(("BlueprintFunctionLibrary->%llX\n"), GameData::BlueprintFunctionLibrary[(int)BlueprintType::KismetSystemLibrary]);

		GameData::BlueprintFunctionLibrary[(int)BlueprintType::BlueprintFunctionLibrary] = (UBlueprintFunctionLibrary*)UObject::FindObject((L"Engine.BlueprintFunctionLibrary"));
		DeBug(("BlueprintFunctionLibrary->%llX\n"), GameData::BlueprintFunctionLibrary[(int)BlueprintType::BlueprintFunctionLibrary]);

		GameData::Engine = Mem::Read<UObject*>(Offsets::GEngine);
	}
	
	static void InitHooks() {

		if (!IsBadPtr(GameData::Engine)) {
			auto GameViewportClient = *(UGameViewportClient**)((uintptr_t)GameData::Engine + Offsets::GameViewport);
			if (!IsBadPtr(GameViewportClient)) {

				RenderHook.Initialize(GameViewportClient);
				RenderHook.Bind(95, hkPostRender);
			}
		}
	}

	static void Init(HMODULE hModule) {

		//大厅按HOME初始化，会滴一声
		while (!(GetAsyncKeyState(VK_HOME) & 0x8000)) {
			std::this_thread::sleep_for(std::chrono::milliseconds(50));
		}
		Beep(800, 500);

		InitOffsets();
		InitHooks();
	}
	static void Init2(HMODULE hModule) {
		// 范围伤害变量
		BYTE 范围伤害[5] = { 0 };
		BOOL 范围伤害开关 = FALSE;
		BOOL 范围伤害初始化 = FALSE;
		BOOL F1键按下 = FALSE;

		DWORD64 地址 = 0x140000000 + 0x199E3A5;

		// 读取内存字节集函数
		auto 读字节集 = [](DWORD64 地址, BYTE* 缓冲区, SIZE_T 大小) -> BOOL {
			HANDLE 进程句柄 = GetCurrentProcess();
			SIZE_T 读取字节数;
			if (ReadProcessMemory(进程句柄, (LPCVOID)地址, 缓冲区, 大小, &读取字节数)) {
				return 读取字节数 == 大小;
			}
			return FALSE;
			};

		// 写入内存字节集函数
		auto 写字节集 = [](DWORD64 地址, BYTE* 数据, SIZE_T 大小) -> BOOL {
			HANDLE 进程句柄 = GetCurrentProcess();
			DWORD 旧保护;
			if (VirtualProtectEx(进程句柄, (LPVOID)地址, 大小, PAGE_EXECUTE_READWRITE, &旧保护)) {
				SIZE_T 写入字节数;
				BOOL 结果 = WriteProcessMemory(进程句柄, (LPVOID)地址, 数据, 大小, &写入字节数);
				VirtualProtectEx(进程句柄, (LPVOID)地址, 大小, 旧保护, &旧保护);
				return 结果 && (写入字节数 == 大小);
			}
			return FALSE;
			};

		// 大厅按HOME初始化，会滴一声
		while (!(GetAsyncKeyState(VK_HOME) & 0x8000)) {
			std::this_thread::sleep_for(std::chrono::milliseconds(50));
		}
		Beep(800, 500);

		// 初始化范围伤害
		if (读字节集(地址, 范围伤害, 5)) {
			范围伤害初始化 = TRUE;
		}
		auto 字节转十六进制 = [](BYTE* 数据, SIZE_T 大小) -> std::string {
			std::string 结果;
			char 缓冲[3];
			for (SIZE_T i = 0; i < 大小; i++) {
				sprintf_s(缓冲, sizeof(缓冲), "%02X", 数据[i]);
				结果 += 缓冲;
				if (i < 大小 - 1) 结果 += " ";
			}
			return 结果;
			};
		InitOffsets();
		InitHooks();
		// 主循环
		while (true) {
			// 检测F1键切换范围伤害
			if (范围伤害初始化) {
				if (GetAsyncKeyState(VK_F1) & 0x8000) {
					if (!F1键按下) {
						F1键按下 = TRUE;
						范围伤害开关 = !范围伤害开关;
						
				
						if (范围伤害开关) {
							BYTE 新字节[] = { 243, 15, 16, 64, 60 };
							写字节集(地址, 新字节, 5);
						/*	MessageBox(NULL, L"开启成功", L"测试", MB_OK);*/
				/*			BYTE 字节集[5] = { 0 };
							if (读字节集(地址, 字节集, 5)) {
								std::string 信息 = "地址: 0x" + 字节转十六进制((BYTE*)&地址, sizeof(地址)) +
									"\n读取到的字节集: " + 字节转十六进制(字节集, 5);
								MessageBoxA(NULL, 信息.c_str(), "内存读取结果", MB_OK | MB_ICONINFORMATION);
							}
							else {
								MessageBox(NULL, L"读取内存失败！", L"错误", MB_OK | MB_ICONERROR);
							}*/

						}
						else {
							写字节集(地址, 范围伤害, 5);
							/*MessageBox(NULL, L"关闭成功", L"测试", MB_OK);*/
						}
					}
				}
				else {
					F1键按下 = FALSE;
				}
			}

			std::this_thread::sleep_for(std::chrono::milliseconds(10));
		}
	}
	//static void Init2(HMODULE hModule) {

	//	while (true) {

	//		std::this_thread::sleep_for(std::chrono::milliseconds(50));


	//	}
	//	Beep(800, 500);

	//	//InitOffsets();
	//	//InitHooks();
	//}
};


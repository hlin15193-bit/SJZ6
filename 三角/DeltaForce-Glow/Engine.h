
template<class T>
struct TArray
{

public:
	T* Data;

	int32_t Count;
	int32_t Max;

	TArray()
	{
		Data = nullptr;
		Max = 0;
		Count = 0;
	}

	int Num() const
	{
		return Count;
	}

	T& operator[](int i)
	{
		return Data[i];
	}

	const T& operator[](int i) const
	{
		return Data[i];
	}

	bool IsValidIndex(int i) const
	{
		return i < Num();
	}

	void Free()
	{
		delete[] Data;
		Count = 0;
		Max = 0;
		Data = nullptr;
	}

	void Add(const T& Element)
	{
		if (GetSlack() <= 3) Reserve(3);

		Data[Count] = Element;
		Count++;
	}

	int32_t GetSlack() const { return Max - Count; }

	void Reserve(int32_t Count)
	{
		Max += Count;
		T* NewData = new T[Max];

		if (Data)
		{
			std::copy(Data, Data + Count, NewData);
			delete[] Data;
		}

		Data = NewData;
	}
};

struct FVector
{
public:
	float                                              X;                                                         // 0x0000(0x0004) (Edit, BlueprintVisible, ZeroConstructor, SaveGame, IsPlainOldData, NoDestructor, HasGetValueTypeHash, NativeAccessSpecifierPublic)
	float                                              Y;                                                         // 0x0004(0x0004) (Edit, BlueprintVisible, ZeroConstructor, SaveGame, IsPlainOldData, NoDestructor, HasGetValueTypeHash, NativeAccessSpecifierPublic)
	float                                              Z;                                                         // 0x0008(0x0004) (Edit, BlueprintVisible, ZeroConstructor, SaveGame, IsPlainOldData, NoDestructor, HasGetValueTypeHash, NativeAccessSpecifierPublic)

	FVector() : X(0), Y(0), Z(0) {}

	FVector(float x, float y, float z) : X(x), Y(y), Z(z) {}

	FVector operator + (const FVector& other) const { return FVector(X + other.X, Y + other.Y, Z + other.Z); }

	FVector operator - (const FVector& other) const { return FVector(X - other.X, Y - other.Y, Z - other.Z); }

	FVector operator * (float scalar) const { return FVector(X * scalar, Y * scalar, Z * scalar); }

	FVector operator * (const FVector& other) const { return FVector(X * other.X, Y * other.Y, Z * other.Z); }

	FVector operator / (float scalar) const { return FVector(X / scalar, Y / scalar, Z / scalar); }
	FVector operator^(const FVector& V) const { return FVector(Y * V.Z - Z * V.Y, Z * V.X - X * V.Z, X * V.Y - Y * V.X); }

	FVector operator / (const FVector& other) const { return FVector(X / other.X, Y / other.Y, Z / other.Z); }

	FVector& operator=  (const FVector& other) { X = other.X; Y = other.Y; Z = other.Z; return *this; }

	FVector& operator+= (const FVector& other) { X += other.X; Y += other.Y; Z += other.Z; return *this; }

	FVector& operator-= (const FVector& other) { X -= other.X; Y -= other.Y; Z -= other.Z; return *this; }

	FVector& operator*= (const float other) { X *= other; Y *= other; Z *= other; return *this; }

	float Dot(const FVector& b) const { return (X * b.X) + (Y * b.Y) + (Z * b.Z); }

	float Distance(FVector v) { return float(sqrt(pow(v.X - X, 2.0) + pow(v.Y - Y, 2.0) + pow(v.Z - Z, 2.0))); }
	float MagnitudeSqr() const { return Dot(*this); }

	float Magnitude() const { return sqrt(MagnitudeSqr()); }

	FVector Unit() const
	{
		const float fMagnitude = Magnitude();
		return FVector(X / fMagnitude, Y / fMagnitude, Z / fMagnitude);
	}

	friend bool operator==(const FVector& first, const FVector& second) { return first.X == second.X && first.Y == second.Y && first.Z == second.Z; }

	friend bool operator!=(const FVector& first, const FVector& second) { return !(first == second); }
};

struct FVector2D
{
public:

	float                                              X;                                                         // 0x0000(0x0004) (Edit, BlueprintVisible, ZeroConstructor, SaveGame, IsPlainOldData, NoDestructor, HasGetValueTypeHash, NativeAccessSpecifierPublic)
	float                                              Y;                                                         // 0x0004(0x0004) (Edit, BlueprintVisible, ZeroConstructor, SaveGame, IsPlainOldData, NoDestructor, HasGetValueTypeHash, NativeAccessSpecifierPublic)

	FVector2D() : X(0), Y(0) {}

	FVector2D(float x, float y) : X(x), Y(y) {}
	bool Zero() const
	{
		return (X > -0.1f && X < 0.1f && Y > -0.1f && Y < 0.1f);
	}
	float ScreenDis(float GameX, float GameY) {
		FVector2D Vec;
		Vec.X = GameX - X;
		Vec.Y = GameY - Y;
		float dis = sqrt(Vec.X * Vec.X + Vec.Y * Vec.Y);
		return dis;
	}
	FVector2D operator + (const FVector2D& other) const { return FVector2D(X + other.X, Y + other.Y); }

	FVector2D operator - (const FVector2D& other) const { return FVector2D(X - other.X, Y - other.Y); }

	FVector2D operator * (float scalar) const { return FVector2D(X * scalar, Y * scalar); }

	FVector2D operator * (const FVector2D& other) const { return FVector2D(X * other.X, Y * other.Y); }

	FVector2D operator / (float scalar) const { return FVector2D(X / scalar, Y / scalar); }

	FVector2D operator / (const FVector2D& other) const { return FVector2D(X / other.X, Y / other.Y); }

	FVector2D& operator=  (const FVector2D& other) { X = other.X; Y = other.Y; return *this; }

	FVector2D& operator+= (const FVector2D& other) { X += other.X; Y += other.Y; return *this; }

	FVector2D& operator-= (const FVector2D& other) { X -= other.X; Y -= other.Y; return *this; }

	FVector2D& operator*= (const float other) { X *= other; Y *= other; return *this; }
};

struct FName {
	int32_t Index;
	int32_t Number;

	std::string GetName()
	{
		wchar_t Unicode[1024];
		auto _Len = Utils::FastCall<int>(Offsets::GetName, this, Unicode);
		std::string name = Utils::WCHAR2String(Unicode);
		auto pos = name.rfind('/');
		if (pos != std::string::npos)
		{
			name = name.substr(pos + 1);
		}
		return name;
	}
	std::wstring GetNameW()
	{
		wchar_t Unicode[1024];
		auto _Len = Utils::FastCall<int>(Offsets::GetName, this, Unicode);
		auto Name = std::wstring(Unicode);
		auto pos = Name.rfind('/');
		if (pos != std::wstring::npos)
		{
			Name = Name.substr(pos + 1);
		}
		return Name;
	}

	static std::string GetName(int id) {
		wchar_t Unicode[1024];
		FName NameID = { id ,0 };
		auto _Len = Utils::FastCall<int>(Offsets::GetName, &NameID, Unicode);
		if (_Len <= 0 || _Len > 1024) {
			return "";
		}
		std::string name = Utils::WCHAR2String(Unicode);
		auto pos = name.rfind('/');
		if (pos != std::string::npos)
		{
			name = name.substr(pos + 1);
		}
		return name;
	}
};

class UField
{
public:
	uint8_t                                        Pad_00[0x18];
	class UField* Next;
	uint8_t                                        Pad_20[0x08];
	FName										   Name;
	uint8_t                                        Pad_30[0x24];
	uint32_t									   Offset;
	uint8_t                                        Pad_58[0x38];
};

class UObject
{
public:
	void**				VFTable;		
	class UClass*		ClassPrivate;	
	class UObject*		OuterPrivate;	
	int32_t				InternalIndex;	
	FName				NamePrivate;	

	bool IsA(void* cmp)
	{
		for (auto super = ClassPrivate; super; super = Mem::Read<UClass*>((ULONG64)super + 0x48))
		{
			if (super == cmp) {
				return true;
			}
		}
		return false;
	}
	void ProcessEvent(void* fn, void* parms)
	{
		auto vtable = *reinterpret_cast<void***>(this);
		auto call = vtable[0x44];
		if (*(BYTE*)call == 0xE9 || *(BYTE*)call == 0xE8)
			return;
		Utils::FastCall<bool>(call, this, fn, parms);
	}
	std::string GetName()
	{
		return  NamePrivate.GetName();
	}
	std::wstring GetNameW()
	{
		return  NamePrivate.GetNameW();
	}
	static UObject* FindObject(const wchar_t* name)
	{
		return Utils::FastCall<UObject*>(Offsets::StaticFindObject, (uintptr_t)0, (uintptr_t)-1, name, false);
	}

};

class UStruct : public UObject
{
public:
	uint8_t			Pad_20[0x28];		// (0x20[0x38]) 
	class UStruct* SuperStruct;		// (0x48[0x08]) 
	uint8_t			Pad_50[0x20];		// (0x50[0x20]) 
	class UField* ChildProperties;	// (0x70[0x08]) 
};

class UClass : public UStruct
{
public:

};

class UCanvas : public UObject {
public:

};

class AActor : public UObject
{
public:

	static UClass* StaticClass()
	{
		static UClass* Class;

		if (!Class) Class = (UClass*)FindObject((L"Engine.Actor"));

		return Class;
	}

	template<typename T>
	inline T As()
	{
		if (!this)
			return nullptr;

		return static_cast<T>(this);
	}
};

class APawn : public AActor
{
public:
	
};

class UWorld : public UObject
{
public:
	
};

class UGameViewportClient : public UObject
{
public:

};

class UGPHealthDataComponent : public AActor
{
public:

	float GetHealth() {
		static UObject* fn = nullptr;
		if (fn == nullptr)
			fn = FindObject((L"GPGameplay.GPHealthDataComponent.GetHealth"));
		struct {

			float ReturnValue;

		} Params{};
		if (fn)
			ProcessEvent(fn, &Params);

		return Params.ReturnValue;

	}
	float GetHealthMax() {
		static UObject* fn = nullptr;
		if (fn == nullptr)
			fn = FindObject((L"GPGameplay.GPHealthDataComponent.GetHealthMax"));
		struct {

			float ReturnValue;

		} Params{};
		if (fn)
			ProcessEvent(fn, &Params);

		return Params.ReturnValue;
	}
};

class UGPTeamComponent : public AActor
{
public:
	int32_t GetTeamID() {
		static UObject* fn = nullptr;
		if (fn == nullptr)
			fn = FindObject((L"GPGameplay.GPTeamComponent.GetTeamID"));
		struct {

			int32_t ReturnValue;

		} Params{};
		if (fn)
			ProcessEvent(fn, &Params);

		return Params.ReturnValue;

	}
	int32_t GetCamp() {
		static UObject* fn = nullptr;
		if (fn == nullptr)
			fn = FindObject((L"GPGameplay.GPTeamComponent.GetCamp"));
		struct {

			int32_t ReturnValue;

		} Params{};
		if (fn)
			ProcessEvent(fn, &Params);

		return Params.ReturnValue;

	}
};

class ACharacter : public APawn
{
public:

	static UClass* StaticClass()
	{
		static UClass* Class;

		if (!Class) Class = (UClass*)FindObject((L"Engine.CHARACTER"));

		return Class;
	}
};

class AIntCharacter : public ACharacter {
public:
	static UClass* StaticClass()
	{
		static UClass* Class;

		if (!Class) Class = (UClass*)FindObject((L"GPGameplay.IntCharacter"));

		return Class;
	}

};

class ACharacterBase : public AIntCharacter {
public:

	static UClass* StaticClass()
	{
		static UClass* Class;

		if (!Class) Class = (UClass*)FindObject((L"GPGameplay.CharacterBase"));

		return Class;
	}

	bool IsDead() {
		static UObject* fn = nullptr;
		if (fn == nullptr)
			fn = FindObject((L"GPGameplay.CharacterBase.IsDead"));
		struct {

			bool ReturnValue;

		} Params{};
		if (fn)
			ProcessEvent(fn, &Params);

		return Params.ReturnValue;

	}
};

class AGPCharacterBase : public ACharacterBase {
public:

	static UClass* StaticClass()
	{
		static UClass* Class;

		if (!Class) Class = (UClass*)FindObject((L"GPGameplay.GPCharacterBase"));

		return Class;
	}

	char IsAlive() {
		static UObject* fn = nullptr;
		if (fn == nullptr)
			fn = FindObject((L"GPGameplay.GPCharacterBase.IsAlive"));
		struct {

			char ReturnValue;

		} Params{};
		if (fn)
			ProcessEvent(fn, &Params);

		return Params.ReturnValue;
	}

	bool IsAI() {
		static UObject* fn = nullptr;
		if (fn == nullptr)
			fn = FindObject((L"GPGameplay.GPCharacterBase.IsAI"));
		struct {

			bool ReturnValue;

		} Params{};
		if (fn)
			ProcessEvent(fn, &Params);

		return Params.ReturnValue;

	}
	bool IsPlayer() {
		static UObject* fn = nullptr;
		if (fn == nullptr)
			fn = FindObject((L"GPGameplay.GPCharacterBase.IsPlayer"));
		struct {

			bool ReturnValue;

		} Params{};
		if (fn)
			ProcessEvent(fn, &Params);

		return Params.ReturnValue;

	}
	UGPTeamComponent* GetTeamComp() {
		UObject* fn = nullptr;
		if (fn == nullptr)
			fn = FindObject((L"GPGameplay.GPCharacterBase.GetTeamComp"));
		struct {

			UGPTeamComponent* ReturnValue;

		} Params{};
		if (fn)
			ProcessEvent(fn, &Params);

		return Params.ReturnValue;

	}
	UGPHealthDataComponent* GetHealthComp() {
		static UObject* fn = nullptr;
		if (fn == nullptr)
			fn = FindObject((L"GPGameplay.GPCharacterBase.GetHealthComp"));
		struct {

			UGPHealthDataComponent* ReturnValue;

		} Params{};
		if (fn)
			ProcessEvent(fn, &Params);

		return Params.ReturnValue;

	}
};

class AGPCharacter : public AGPCharacterBase {
public:

	static UClass* StaticClass()
	{
		static UClass* Class;

		if (!Class) Class = (UClass*)FindObject((L"GPGameplay.GPCharacter"));

		return Class;
	}
};

class ADFMCharacter : public AGPCharacter {
public:

	static UClass* StaticClass()
	{
		static UClass* Class;

		if (!Class) Class = (UClass*)FindObject((L"DFMGameplay.DFMCharacter"));

		return Class;
	}
};

class UBlueprintFunctionLibrary : public UObject
{
public:
	
	void GetAllActorsOfClass(UObject* WorldContextObject, UClass* ActorClass, TArray<AActor*>* OutActors)
	{
		static UObject* fn = nullptr;
		if (fn == nullptr)
			fn = FindObject((L"Engine.GameplayStatics.GetAllActorsOfClass"));
		struct
		{
			UObject* WorldContextObject;                                        // (ConstParm, Parm, ZeroConstructor, IsPlainOldData, NoDestructor, HasGetValueTypeHash, NativeAccessSpecifierPublic)
			UClass* ActorClass;                                                // (Parm, ZeroConstructor, IsPlainOldData, NoDestructor, UObjectWrapper, HasGetValueTypeHash, NativeAccessSpecifierPublic)
			TArray<AActor*>                              OutActors;                                                 // (Parm, OutParm, ZeroConstructor, NativeAccessSpecifierPublic)
		} params{};
		params.WorldContextObject = WorldContextObject;
		params.ActorClass = ActorClass;
		if (fn)
			ProcessEvent(fn, &params);
		if (OutActors != nullptr)
			*OutActors = params.OutActors;

	}
	bool IsLocalPlayer(UObject* WorldContextObject)
	{
		static UObject* fn = nullptr;
		if (fn == nullptr)
			fn = FindObject((L"GPGameplay.GameplayBlueprintHelper.IsLocalPlayer"));
		struct {
			UObject* WorldContextObject;
			bool ReturnValue;
		} Params{};
		Params.WorldContextObject = WorldContextObject;
		if (fn)
			ProcessEvent(fn, &Params);
		return Params.ReturnValue;
	}
	uintptr_t GetGPGameState(UObject* WorldContextObject)
	{
		static UObject* fn = nullptr;
		if (fn == nullptr)
			fn = FindObject((L"GPGameplay.GameplayBlueprintHelper.GetGPGameState"));
		struct {
			UObject* WorldContextObject;
			uintptr_t ReturnValue;
		} Params{};
		Params.WorldContextObject = WorldContextObject;
		if (fn)
			ProcessEvent(fn, &Params);
		return Params.ReturnValue;
	}
	AGPCharacter* GetLocalGPCharacter(UObject* WorldContextObject)
	{
		static UObject* fn = nullptr;
		if (fn == nullptr)
			fn = FindObject((L"GPGameplay.GameplayBlueprintHelper.GetLocalGPCharacter"));
		struct {
			UObject* WorldContextObject;
			AGPCharacter* ReturnValue;
		} Params{};
		Params.WorldContextObject = WorldContextObject;
		if (fn)
			ProcessEvent(fn, &Params);
		return Params.ReturnValue;
	}
	enum  EMainFlowState GetMainFlowState()
	{
		static UObject* fn = nullptr;
		if (fn == nullptr)
			fn = FindObject((L"GPSettings.GPScalabilityBlueprintTools.GetMainFlowState"));
		struct {
			enum  EMainFlowState ReturnValue;
		} Params{};
		if (fn)
			ProcessEvent(fn, &Params);
		return Params.ReturnValue;
	}
	int32_t GetGameMode()
	{
		static UObject* fn = nullptr;
		if (fn == nullptr)
			fn = FindObject((L"GPSettings.GPScalabilityBlueprintTools.GetGameMode"));
		struct {
			int32_t ReturnValue;
		} Params{};
		if (fn)
			ProcessEvent(fn, &Params);
		return Params.ReturnValue;
	}
};

class UGPOutLineEffectComponent : public UObject {
public:
	void PlayOutLineEffect(enum class EOutLineEffectType OutLineType) {
		static UObject* fn = nullptr;
		if (fn == nullptr)
			fn = FindObject((L"GPGameplay.GPOutLineEffectComponent.PlayOutLineEffect"));
		struct
		{
			enum class EOutLineEffectType OutLineType;
		} params{};
		params.OutLineType = OutLineType;
		if (fn)
			ProcessEvent(fn, &params);
	}

};

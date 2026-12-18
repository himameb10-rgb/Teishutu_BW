#pragma once
#include "Publics.h"
#include "Sound.h"

#define DRAWGRAPHCOUNTDEFAULT 60

enum PlzEffect
{
	NO_Plz,
	My_Plz,
	Enemy_Plz,
	Plz_Max
};

class SpecialMoveBase
{
public:
	SpecialMoveBase(int owner);
	virtual ~SpecialMoveBase();
	virtual void Update();
	virtual void CustomUpdate() = 0;
	virtual int GetGraphHandle();
	virtual int GetExplanationHnadle();
	virtual void ChangeisSelected(bool change);
	virtual bool GetisSelected();
	virtual bool GetisPlaying();
	virtual void ChangeisPlaying(bool change);
	virtual PlzEffect GetPlzEffect();
	virtual int GetDrawGraphCount();
	virtual int GetCost();
protected:
	int ownerID;

	int graphHandle;
	int explanationHandle;
	bool isSelected;

	int cost;

	bool isPlaying;

	int drawGraphCount;

	SEs specialmovese;
	bool finished_Initialprocessing;

	bool finished_CustomUpdateInitialprocessing;

	PlzEffect plzeffect;
};


#pragma region KUTINAWAのクラス
class KUTINAWASpecial_1 : public SpecialMoveBase
{
public:
	KUTINAWASpecial_1(int owner); // ★引数を追加
	void CustomUpdate() override;
};

class KUTINAWASpecial_2 : public SpecialMoveBase
{
public:
	KUTINAWASpecial_2(int owner); // ★引数を追加
	void CustomUpdate() override;
	void ChangeisPlaying(bool change) override;
protected:
	bool isturnKUTINAWA;
};

class KUTINAWASpecial_3 : public SpecialMoveBase
{
public:
	KUTINAWASpecial_3(int owner); // ★引数を追加
	void CustomUpdate() override;
};

class KUTINAWASpecial_4 : public SpecialMoveBase
{
public:
	KUTINAWASpecial_4(int owner); // ★引数を追加
	void CustomUpdate() override;
	void ChangeisPlaying(bool change) override;
};
#pragma endregion

#pragma region MOMOTARIのクラス
class MOMOTARISpecial_1 : public SpecialMoveBase
{
public:
	MOMOTARISpecial_1(int owner); // ★引数を追加
	void CustomUpdate() override;
};

class MOMOTARISpecial_2 : public SpecialMoveBase
{
public:
	MOMOTARISpecial_2(int owner); // ★引数を追加
	void CustomUpdate() override;
};

class MOMOTARISpecial_3 : public SpecialMoveBase
{
public:
	MOMOTARISpecial_3(int owner); // ★引数を追加
	void CustomUpdate() override;
};

class MOMOTARISpecial_4 : public SpecialMoveBase
{
public:
	MOMOTARISpecial_4(int owner); // ★引数を追加
	void CustomUpdate() override;
	void ChangeisPlaying(bool change) override;
};
#pragma endregion

#pragma region HALIのクラス
class HALISpecial_1 : public SpecialMoveBase
{
public:
	HALISpecial_1(int owner); // ★引数を追加
	void CustomUpdate() override;
};

class HALISpecial_2 : public SpecialMoveBase
{
public:
	HALISpecial_2(int owner); // ★引数を追加
	void CustomUpdate() override;
};

class HALISpecial_3 : public SpecialMoveBase
{
public:
	HALISpecial_3(int owner); // ★引数を追加
	void CustomUpdate() override;
};

class HALISpecial_4 : public SpecialMoveBase
{
public:
	HALISpecial_4(int owner); // ★引数を追加
	void CustomUpdate() override;
	void ChangeisPlaying(bool change) override;
};
#pragma endregion

#pragma region GAMAのクラス
class GAMASpecial_1 : public SpecialMoveBase
{
public:
	GAMASpecial_1(int owner); // ★引数を追加
	void CustomUpdate() override;
};

class GAMASpecial_2 : public SpecialMoveBase
{
public:
	GAMASpecial_2(int owner); // ★引数を追加
	void CustomUpdate() override;
};

class GAMASpecial_3 : public SpecialMoveBase
{
public:
	GAMASpecial_3(int owner); // ★引数を追加
	void CustomUpdate() override;
};

class GAMASpecial_4 : public SpecialMoveBase
{
public:
	GAMASpecial_4(int owner); // ★引数を追加
	void CustomUpdate() override;
	void ChangeisPlaying(bool change) override;
};
#pragma endregion

#pragma region DOMINICAのクラス
class DOMINICASpecial_1 : public SpecialMoveBase
{
public:
	DOMINICASpecial_1(int owner); // ★引数を追加
	void CustomUpdate() override;
};

class DOMINICASpecial_2 : public SpecialMoveBase
{
public:
	DOMINICASpecial_2(int owner); // ★引数を追加
	void CustomUpdate() override;
};

class DOMINICASpecial_3 : public SpecialMoveBase
{
public:
	DOMINICASpecial_3(int owner); // ★引数を追加
	void CustomUpdate() override;
	void ChangeisPlaying(bool change) override;
protected:
	bool isturnDOMINICA;
};

class DOMINICASpecial_4 : public SpecialMoveBase
{
public:
	DOMINICASpecial_4(int owner); // ★引数を追加
	void CustomUpdate() override;
	void ChangeisPlaying(bool change) override;
};
#pragma endregion

#pragma region MAGGOTのクラス
class MAGGOTSpecial_1 : public SpecialMoveBase
{
public:
	MAGGOTSpecial_1(int owner); // ★引数を追加
	void CustomUpdate() override;
};

class MAGGOTSpecial_2 : public SpecialMoveBase
{
public:
	MAGGOTSpecial_2(int owner); // ★引数を追加
	void CustomUpdate() override;
};

class MAGGOTSpecial_3 : public SpecialMoveBase
{
public:
	MAGGOTSpecial_3(int owner); // ★引数を追加
	void CustomUpdate() override;
};

class MAGGOTSpecial_4 : public SpecialMoveBase
{
public:
	MAGGOTSpecial_4(int owner); // ★引数を追加
	void CustomUpdate() override;
	void ChangeisPlaying(bool change) override;
};
#pragma endregion
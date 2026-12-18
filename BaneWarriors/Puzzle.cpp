#include "Puzzle.h"
#include "Publics.h"

Puzzle::Puzzle()
{
	for (int i = 0; i < PUZZLEBORDHEIGHT; i++)
	{
		for (int j = 0; j < PUZZLEBORDWIDTH; j++)
		{
			int upball; 
			int leftball;

			if (i - 1 >= 0) upball = puzzlebord[i - 1][j]->GetType();
			else upball = BallType::Balls_Max;

			if (j - 1 >= 0) leftball = puzzlebord[i][j - 1]->GetType();
			else leftball = BallType::Balls_Max;

			// 灰,オールマイティ以外のボールからランダムで選ぶ
			int type = GetRand(BallType::Heal_Ball);
			while (1)
			{
				// 灰,オールマイティ以外のボールからランダムで選ぶ
				type = GetRand(BallType::Heal_Ball);

				if (type != upball && type != leftball) break;
			}
			
			puzzlebord[i][j] = BallCreate(type);

			alreadyLook[i][j] = NOTYET;
		}
	}

	cursor_x = 0;
	cursor_y = 0;
	selectedBall_x = NOSELECT;
	selectedBall_y = NOSELECT;

	isDroping = false;

	powerups.attack = 0;
	powerups.defense = 0;
	powerups.heal = 0;
	powerups.special = 0;
	powerups.stan = 0;

	isPlayed = false;
}

Puzzle::~Puzzle()
{
	for (int i = 0; i < PUZZLEBORDHEIGHT; i++)
	{
		for (int j = 0; j < PUZZLEBORDWIDTH; j++)
		{
			delete puzzlebord[i][j];
			puzzlebord[i][j] = nullptr;
		}
	}
}

void Puzzle::Reset()
{
	for (int i = 0; i < PUZZLEBORDHEIGHT; i++)
	{
		for (int j = 0; j < PUZZLEBORDWIDTH; j++)
		{
			delete puzzlebord[i][j];
			puzzlebord[i][j] = nullptr;
		}
	}

	for (int i = 0; i < PUZZLEBORDHEIGHT; i++)
	{
		for (int j = 0; j < PUZZLEBORDWIDTH; j++)
		{
			int upball;
			int leftball;

			if (i - 1 >= 0) upball = puzzlebord[i - 1][j]->GetType();
			else upball = BallType::Balls_Max;

			if (j - 1 >= 0) leftball = puzzlebord[i][j - 1]->GetType();
			else leftball = BallType::Balls_Max;

			// 灰,オールマイティ以外のボールからランダムで選ぶ
			int type = GetRand(BallType::Heal_Ball);
			while (1)
			{
				// 灰,オールマイティ以外のボールからランダムで選ぶ
				type = GetRand(BallType::Heal_Ball);

				if (type != upball && type != leftball) break;
			}

			puzzlebord[i][j] = BallCreate(type);

			alreadyLook[i][j] = NOTYET;
		}
	}
}

void Puzzle::Update()
{
	if (isDroping)
	{
		bool stilldroping = false;

		// 縦の長さ分繰り返す
		for (int i = PUZZLEBORDHEIGHT - 1; i >= 0; i--)
		{
			// 横の長さ分繰り返す
			for (int j = PUZZLEBORDWIDTH - 1; j >= 0 ; j--)
			{
				// このマスが空でなければ落下中か取得する。落下中ならば
				if (puzzlebord[i][j] != nullptr && puzzlebord[i][j]->GetDroping())
				{
					// ★ 1マス下にすでに止まっているボールがあるなら止まる
					if (i + 1 < PUZZLEBORDHEIGHT && puzzlebord[i + 1][j] != nullptr && !puzzlebord[i + 1][j]->GetDroping())
					{
						puzzlebord[i][j]->ChangeDroping(false);
						continue;
					}

					// 落下のカウントを進める
					puzzlebord[i][j]->AddDropCount();

					// 一マス分落下していたら
					if (puzzlebord[i][j]->GetDropCount() >= BALLSIZE)
					{
						// 落下中を終了する
						puzzlebord[i][j]->ChangeDroping(false);

						// 一マス下にアドレスを作成する
						puzzlebord[i + 1][j] = puzzlebord[i][j];

						// 元居たところはnullポインタにしておく
						puzzlebord[i][j] = nullptr;
					}
					else
					{
						stilldroping = true;
					}
				}				
			}
		}

		if (!stilldroping)
		{
			isDroping = false;

			// 盤面に穴が残っていないか確認してから判定する
			bool hasHole = false;
			for (int i = 0; i < PUZZLEBORDHEIGHT && !hasHole; i++)
			{
				for (int j = 0; j < PUZZLEBORDWIDTH; j++)
				{
					if (puzzlebord[i][j] == nullptr)
					{
						hasHole = true; break; 
					}
				}
			}
					
			if(!hasHole) ChackMatches();
		}

		return;
	}
	
	{
		bool isdeletedposis = false;

		// 縦の長さ分繰り返す
		for (int i = 0; i < PUZZLEBORDHEIGHT; i++)
		{
			// 横の長さ分繰り返す
			for (int j = 0; j < PUZZLEBORDWIDTH; j++)
			{
				// ボールが消えている場所があったら
				if (puzzlebord[i][j] == nullptr)
				{
					LookForBallAndChangeDraping(j, i - 1);

					isDroping = true;
					isdeletedposis = true;
				}
			}
		}

		if (isdeletedposis)
		{
			isDroping = true;
			return;
		}
	}

	// 消すボールの配列をまとめる配列が空じゃなければ
	if (!disappearArray.empty())
	{
		BlinkAndDelete(true);

		return;
	}

	if (previousInput[KeyInput::Cancel] == false && nowInput[KeyInput::Cancel] == true)
	{
		CancelSelect();
	}

	// 前フレームに上入力がなくて、今回あったら
	if (previousInput[KeyInput::Up] == false && nowInput[KeyInput::Up] == true)
	{
		// 選択されていない時はフリー、選択中は左右移動がなければ
		if ((selectedBall_x == NOSELECT && selectedBall_y == NOSELECT) || cursor_x == selectedBall_x)
		{
			// カーソルの位置を一つ上に動かす
			cursor_y--;

			// 選択済みの場所があれば
			if (selectedBall_x != NOSELECT && selectedBall_y != NOSELECT)
			{
				// 選択した位置から２マス以上上にはいかない
				if (cursor_y < selectedBall_y - 1) cursor_y = selectedBall_y - 1;
			}

			// 0より上(範囲外)にはいかない
			if (cursor_y < 0) cursor_y = 0;
		}
	}

	// 前フレームに下入力がなくて、今回あったら
	if (previousInput[KeyInput::Down] == false && nowInput[KeyInput::Down] == true)
	{
		// 選択されていない時はフリー、選択中は左右移動がなければ
		if ((selectedBall_x == NOSELECT && selectedBall_y == NOSELECT) || cursor_x == selectedBall_x)
		{
			// カーソルの位置を一つ下に動かす
			cursor_y++;

			// 選択済みの場所があれば
			if (selectedBall_x != NOSELECT && selectedBall_y != NOSELECT)
			{
				// 選択した位置から２マス以上下にはいかない
				if (cursor_y > selectedBall_y + 1) cursor_y = selectedBall_y + 1;
			}

			// 高さの上限より下(範囲外)にはいかない
			if (cursor_y >= PUZZLEBORDHEIGHT) cursor_y = PUZZLEBORDHEIGHT - 1;
		}
	}

	// 前フレームに左入力がなくて、今回あったら
	if (previousInput[KeyInput::Left] == false && nowInput[KeyInput::Left] == true)
	{
		// 選択されていない時はフリー、選択中は上下移動がなければ
		if ((selectedBall_x == NOSELECT && selectedBall_y == NOSELECT) || cursor_y == selectedBall_y)
		{
			// カーソルの位置を一つ左に動かす
			cursor_x--;

			// 選択済みの場所があれば
			if (selectedBall_x != NOSELECT && selectedBall_y != NOSELECT)
			{
				// 選択した位置から２マス以上左にはいかない
				if (cursor_x < selectedBall_x - 1) cursor_x = selectedBall_x - 1;
			}

			// 0より左(範囲外)にはいかない
			if (cursor_x < 0) cursor_x = 0;
		}
	}

	// 前フレームに右入力がなくて、今回あったら
	if (previousInput[KeyInput::Right] == false && nowInput[KeyInput::Right] == true)
	{
		// 選択されていない時はフリー、選択中は上下移動がなければ
		if ((selectedBall_x == NOSELECT && selectedBall_y == NOSELECT) || cursor_y == selectedBall_y)
		{
			// カーソルの位置を一つ右に動かす
			cursor_x++;

			// 選択済みの場所があれば
			if (selectedBall_x != NOSELECT && selectedBall_y != NOSELECT)
			{
				// 選択した位置から２マス以上右にはいかない
				if (cursor_x > selectedBall_x + 1) cursor_x = selectedBall_x + 1;
			}

			// 幅の上限より右(範囲外)にはいかない
			if (cursor_x >= PUZZLEBORDWIDTH) cursor_x = PUZZLEBORDWIDTH - 1;
		}
	}

	// 前フレームに決定の入力がなくて、今回あったら
	if (previousInput[KeyInput::Decision] == false && nowInput[KeyInput::Decision] == true)
	{
		// まだ選択されたマスがなかったら
		if (selectedBall_x == NOSELECT && selectedBall_y == NOSELECT)
		{
			// 現在のカーソルの位置を選択された位置にする
			selectedBall_x = cursor_x;
			selectedBall_y = cursor_y;

			// ボールの選択されているフラグを立てる
			puzzlebord[selectedBall_y][selectedBall_x]->ChangeSelected(true);
		}
		// 選択されたマスがあったら
		else
		{
			if (cursor_x == selectedBall_x && cursor_y == selectedBall_y) return;

			SwapBall(selectedBall_x, selectedBall_y, cursor_x, cursor_y);

			//// 選択されたマスのボールを一時的に仮の場所に移す
			//BallBase* tempBall = puzzlebord[selectedBall_y][selectedBall_x];

			//// 今回決定が押された位置のボールを選択されたマスに移動する
			//puzzlebord[selectedBall_y][selectedBall_x] = puzzlebord[cursor_y][cursor_x];
			//// 一時的に映していたボールを今回選択された位置に移動する
			//puzzlebord[cursor_y][cursor_x] = tempBall;

			// ボールの選択されているフラグを下ろす
			puzzlebord[cursor_y][cursor_x]->ChangeSelected(false);

			// 選択されたマスをなくす
			selectedBall_x = NOSELECT;
			selectedBall_y = NOSELECT;

			ChangeisPlayed(true);
		}
	}

	ChackMatches();
}

void Puzzle::EnemyPlay()
{
	if (isDroping)
	{
		bool stilldroping = false;

		// 縦の長さ分繰り返す
		for (int i = PUZZLEBORDHEIGHT - 1; i >= 0; i--)
		{
			// 横の長さ分繰り返す
			for (int j = PUZZLEBORDWIDTH - 1; j >= 0; j--)
			{
				// このマスが空でなければ落下中か取得する。落下中ならば
				if (puzzlebord[i][j] != nullptr && puzzlebord[i][j]->GetDroping())
				{
					// ★ 1マス下にすでに止まっているボールがあるなら止まる
					if (i + 1 < PUZZLEBORDHEIGHT && puzzlebord[i + 1][j] != nullptr && !puzzlebord[i + 1][j]->GetDroping())
					{
						puzzlebord[i][j]->ChangeDroping(false);
						continue;
					}

					// 落下のカウントを進める
					puzzlebord[i][j]->AddDropCount();

					// 一マス分落下していたら
					if (puzzlebord[i][j]->GetDropCount() >= BALLSIZE)
					{
						// 落下中を終了する
						puzzlebord[i][j]->ChangeDroping(false);

						// 一マス下にアドレスを作成する
						puzzlebord[i + 1][j] = puzzlebord[i][j];

						// 元居たところはnullポインタにしておく
						puzzlebord[i][j] = nullptr;
					}
					else
					{
						stilldroping = true;
					}
				}
			}
		}

		if (!stilldroping)
		{
			isDroping = false;

			// 盤面に穴が残っていないか確認してから判定する
			bool hasHole = false;
			for (int i = 0; i < PUZZLEBORDHEIGHT && !hasHole; i++)
			{
				for (int j = 0; j < PUZZLEBORDWIDTH; j++)
				{
					if (puzzlebord[i][j] == nullptr)
					{
						hasHole = true; break;
					}
				}
			}

			if (!hasHole) ChackMatches();
		}

		return;
	}

	{
		bool isdeletedposis = false;

		// 縦の長さ分繰り返す
		for (int i = 0; i < PUZZLEBORDHEIGHT; i++)
		{
			// 横の長さ分繰り返す
			for (int j = 0; j < PUZZLEBORDWIDTH; j++)
			{
				// ボールが消えている場所があったら
				if (puzzlebord[i][j] == nullptr)
				{
					LookForBallAndChangeDraping(j, i - 1);

					isDroping = true;
					isdeletedposis = true;
				}
			}
		}

		if (isdeletedposis)
		{
			isDroping = true;
			return;
		}
	}

	// 消すボールの配列をまとめる配列が空じゃなければ
	if (!disappearArray.empty())
	{
		BlinkAndDelete(true);

		return;
	}

	for (int i = PUZZLEBORDHEIGHT - 1; i >= 0; i--)
	{
		for (int j = PUZZLEBORDWIDTH - 1; j >= 0; j--)
		{
			if ((i + 1) < PUZZLEBORDHEIGHT)
			{
				SwapBall(j, i, j, i + 1);

				/*BallBase* tempBall = puzzlebord[i][j];
				puzzlebord[i][j] = puzzlebord[i + 1][j];
				puzzlebord[i + 1][j] = tempBall;*/

				ChackMatches();

				if (!disappearArray.empty())
				{
					ChangeisPlayed(true);

					return;
				}
				else
				{
					SwapBall(j, i, j, i + 1);

					/*BallBase* tempBall = puzzlebord[i][j];
					puzzlebord[i][j] = puzzlebord[i + 1][j];
					puzzlebord[i + 1][j] = tempBall;*/
				}
			}

			if ((i - 1) >= 0)
			{
				SwapBall(j, i, j, i - 1);

				/*BallBase* tempBall = puzzlebord[i][j];
				puzzlebord[i][j] = puzzlebord[i - 1][j];
				puzzlebord[i - 1][j] = tempBall;*/

				ChackMatches();

				if (!disappearArray.empty())
				{
					ChangeisPlayed(true);

					return;
				}
				else
				{
					SwapBall(j, i, j, i - 1);

					/*BallBase* tempBall = puzzlebord[i][j];
					puzzlebord[i][j] = puzzlebord[i - 1][j];
					puzzlebord[i - 1][j] = tempBall;*/
				}
			}

			if ((j + 1) < PUZZLEBORDWIDTH)
			{
				SwapBall(j, i, j + 1, i);

				/*BallBase* tempBall = puzzlebord[i][j];
				puzzlebord[i][j] = puzzlebord[i][j + 1];
				puzzlebord[i][j + 1] = tempBall;*/

				ChackMatches();

				if (!disappearArray.empty())
				{
					ChangeisPlayed(true);

					return;
				}
				else
				{
					SwapBall(j, i, j + 1, i);

					/*BallBase* tempBall = puzzlebord[i][j];
					puzzlebord[i][j] = puzzlebord[i][j + 1];
					puzzlebord[i][j + 1] = tempBall;*/
				}
			}

			if ((j - 1) >= 0)
			{
				SwapBall(j, i, j - 1, i);

				/*BallBase* tempBall = puzzlebord[i][j];
				puzzlebord[i][j] = puzzlebord[i][j - 1];
				puzzlebord[i][j - 1] = tempBall;*/

				ChackMatches();

				if (!disappearArray.empty())
				{
					ChangeisPlayed(true);

					return;
				}
				else
				{
					SwapBall(j, i, j - 1, i);

					/*BallBase* tempBall = puzzlebord[i][j];
					puzzlebord[i][j] = puzzlebord[i][j - 1];
					puzzlebord[i][j - 1] = tempBall;*/
				}
			}
		}
	}

	int randm_x = GetRand(PUZZLEBORDWIDTH - 1);
	int randm_y = GetRand(PUZZLEBORDHEIGHT - 1);

	if (randm_x + 1 < PUZZLEBORDWIDTH) SwapBall(randm_x, randm_y, randm_x + 1, randm_y);
	else if (randm_y + 1 < PUZZLEBORDHEIGHT) SwapBall(randm_x, randm_y, randm_x, randm_y + 1);
	else SwapBall(randm_x, randm_y, randm_x - 1, randm_y);
}

void Puzzle::Draw(int Pos_x, int Pos_y, bool drawcursor)
{
	for (int i = 0; i < PUZZLEBORDHEIGHT; i++)
	{
		// 横の長さ分繰り返す
		for (int j = 0; j < PUZZLEBORDWIDTH; j++)
		{
			if(puzzlebord[i][j] != nullptr) puzzlebord[i][j]->Draw(Pos_x +(j * BALLSIZE), Pos_y + (i * BALLSIZE));
		}
	}

	if (drawcursor)
	{
		DrawFlame(Pos_x + (cursor_x * BALLSIZE), Pos_y + (cursor_y * BALLSIZE),
			Pos_x + (cursor_x * BALLSIZE) + BALLSIZE, Pos_y + (cursor_y * BALLSIZE) + BALLSIZE,
			2.0f, GetColor(255, 0, 0));
	}
}

void Puzzle::LookForLump(int x, int y, int type, std::vector<DeletePoint> &tempvector)
{
	// ボードの範囲外なら終了する
	if (x < 0 || x >= PUZZLEBORDWIDTH || y < 0 || y >= PUZZLEBORDHEIGHT) return;
	// このマスがnullだったら終了する
	if (puzzlebord[y][x] == nullptr) return;	
	// 既に探査済みなら終了する
	if (alreadyLook[y][x] == ALREADY) return;
	// タイプが指定と違ったら終了する
	if (puzzlebord[y][x]->GetType() != type && puzzlebord[y][x]->GetType() != BallType::Almighty_Ball) return;

	// 探査済みにする
	alreadyLook[y][x] = ALREADY;

	// 消す（かも）の配列に追加する（この配列のサイズが3以上になったら消す）
	tempvector.push_back(DeletePoint{x, y});

	// 上下左右の四方向にも行う
	LookForLump(x + 1, y, type, tempvector);
	LookForLump(x - 1, y, type, tempvector);
	LookForLump(x, y + 1, type, tempvector);
	LookForLump(x, y - 1, type, tempvector);
}

void Puzzle::LookForBallAndChangeDraping(int x, int y)
{
	if (y < 0)
	{
		// 灰以外のボールからランダムで決定
		int type = GetRand(BallType::Almighty_Ball);
		// オールマイティは生成確率を低くしたいので、オールマイティだった場合は再抽選（ここでもオールマイティだったらオールマイティを生成）
		if (type == BallType::Almighty_Ball) type = GetRand(BallType::Almighty_Ball);
		puzzlebord[y + 1][x] = BallCreate(type);
		puzzlebord[y + 1][x]->ChangeDroping(true);
	}
	else
	{
		if (puzzlebord[y][x] == nullptr) LookForBallAndChangeDraping(x, y - 1);
		else puzzlebord[y][x]->ChangeDroping(true);
	}
}

bool Puzzle::GetBordBusy()
{
	// 落下処理中
	if (isDroping) return true;

	// 消去待ちの塊が残っている
	if (!disappearArray.empty()) return true;

	// 盤面に穴（まだ補充されていないマス）がある
	for (int i = 0; i < PUZZLEBORDHEIGHT; i++)
	{
		for (int j = 0; j < PUZZLEBORDWIDTH; j++)
		{
			if (puzzlebord[i][j] == nullptr) return true;
		}
	}

	return false;
}

void Puzzle::CancelSelect()
{
	for (int i = 0; i < PUZZLEBORDHEIGHT; i++)
	{
		// 横の長さ分繰り返す
		for (int j = 0; j < PUZZLEBORDWIDTH; j++)
		{
			puzzlebord[i][j]->ChangeSelected(false);
		}
	}

	// 選択されたマスをなくす
	selectedBall_x = NOSELECT;
	selectedBall_y = NOSELECT;
}

void Puzzle::AddPowerUps(int type, int amount)
{
	switch (type)
	{
	case BallType::Attack_Ball:		powerups.attack += amount;
		break;
	case BallType::Defense_Ball:	powerups.defense += amount;
		break;
	case BallType::Stan_Ball:		powerups.stan += amount;
		break;
	case BallType::Heal_Ball:		powerups.heal += amount;
		break;
	case BallType::Special_Ball:	powerups.special += amount;
		break;
	default:
		break;
	}
}

int Puzzle::GetPowerUp(int type)
{
	switch (type)
	{
	case BallType::Attack_Ball: return powerups.attack;
		break;
	case BallType::Defense_Ball: return powerups.defense;
		break;
	case BallType::Heal_Ball: return powerups.heal;
		break;
	case BallType::Special_Ball: return powerups.special;
		break;
	case BallType::Stan_Ball: return powerups.stan;
		break;
	default:
		break;
	}
}

void Puzzle::ResetPowerUp()
{
	powerups.attack = 0;
	powerups.defense = 0;
	powerups.heal = 0;
	powerups.special = 0;
	powerups.stan = 0;
}

void Puzzle::ChangeisPlayed(bool change)
{
	isPlayed = change;
}

bool Puzzle::GetisPlayed()
{
	return isPlayed;
}

void Puzzle::ChackMatches()
{

	// 縦の長さ分繰り返す
	for (int i = 0; i < PUZZLEBORDHEIGHT; i++)
	{
		// 横の長さ分繰り返す
		for (int j = 0; j < PUZZLEBORDWIDTH; j++)
		{
			// すべてのマスを未探索にする
			alreadyLook[i][j] = NOTYET;
		}
	}

	// 縦の長さ分繰り返す
	for (int i = 0; i < PUZZLEBORDHEIGHT; i++)
	{
		// 横の長さ分繰り返す
		for (int j = 0; j < PUZZLEBORDWIDTH; j++)
		{
			if (puzzlebord[i][j] == nullptr) continue;

			// ボードのこの場所がオールマイティ以外の未探索の場所なら
			if (puzzlebord[i][j]->GetType() != BallType::Almighty_Ball && alreadyLook[i][j] == NOTYET)
			{
				// 縦の長さ分繰り返す
				for (int y = 0; y < PUZZLEBORDHEIGHT; y++)
				{
					// 横の長さ分繰り返す
					for (int x = 0; x < PUZZLEBORDWIDTH; x++)
					{
						if (puzzlebord[i][j] == nullptr) continue;

						// オールマイティが探索済みになっていたら未探索にする
						if (puzzlebord[y][x]->GetType() == BallType::Almighty_Ball && alreadyLook[y][x] == ALREADY)
						{
							alreadyLook[y][x] = NOTYET;
						}
					}
				}

				// 消す（かも）の配列（この配列のサイズが3以上になったら消す）
				PossibilityDelete tempdeleteballs;

				// 場所、タイプを指定していくつつながってるか調べる
				LookForLump(j, i, puzzlebord[i][j]->GetType(), tempdeleteballs.vector);
				tempdeleteballs.type = puzzlebord[i][j]->GetType();

				// 消す（かも）の配列のサイズが3以上だったら消す配列の配列に入れる
				if (tempdeleteballs.vector.size() >= 3)
				{
					disappearArray.push_back(tempdeleteballs);
				}
			}
		}
	}
}

void Puzzle::SearchATypeAndAddDisappearArray(BallType type)
{
	std::vector<DeletePoint> vector;

	for (int i = 0; i < PUZZLEBORDHEIGHT; i++)
	{
		for (int j = 0; j < PUZZLEBORDWIDTH; j++)
		{
			if (puzzlebord[i][j] == nullptr) continue;

			if (puzzlebord[i][j]->GetType() == type)
			{
				vector.push_back(DeletePoint{ j, i });
			}
		}
	}

	disappearArray.push_back(PossibilityDelete{ vector, type });
}

void Puzzle::BlinkAndDelete(bool powerup)
{
	// 配列の最初から最後まで(eraseを使うのでこの形)
	for (auto array = disappearArray.begin(); array != disappearArray.end();)
	{
		bool alldeleted = true;

		// 配列の最初から最後まで
		for (DeletePoint pos : array->vector)
		{
			if (puzzlebord[pos.y][pos.x] == nullptr) continue;

			if (!puzzlebord[pos.y][pos.x]->GetDeleteFlag())
			{
				puzzlebord[pos.y][pos.x]->ChangeDeleteFlag(true);

				alldeleted = false;
			}
			else if (puzzlebord[pos.y][pos.x]->GetDeleteBlinkingTimer() < 0)
			{
				// ボールの実体を消す
				delete puzzlebord[pos.y][pos.x];

				// 消したとこはnullptrを入れておく
				puzzlebord[pos.y][pos.x] = nullptr;
			}
			else
			{
				alldeleted = false;
			}
		}

		if (alldeleted)
		{
			if(powerup) AddPowerUps(array->type, array->vector.size());

			// 中身のボールがすべて消えた配列を「配列をまとめる配列」からスペースごと消す
			array = disappearArray.erase(array);
		}
		else
		{
			array++;
		}
	}
}

void Puzzle::JustDelete(bool powerup)
{
	// 配列の最初から最後まで(eraseを使うのでこの形)
	for (auto array = disappearArray.begin(); array != disappearArray.end();)
	{
		// 配列の最初から最後まで
		for (DeletePoint pos : array->vector)
		{
			if (puzzlebord[pos.y][pos.x] == nullptr) continue;

			// ボールの実体を消す
			delete puzzlebord[pos.y][pos.x];
			
			// 消したとこはnullptrを入れておく
			puzzlebord[pos.y][pos.x] = nullptr;
		}

		if (powerup) AddPowerUps(array->type, array->vector.size());

		// 中身のボールがすべて消えた配列を「配列をまとめる配列」からスペースごと消す
		array = disappearArray.erase(array);
	}
}

void Puzzle::FillTheEmpty(BallType type)
{
	int ball;

	for(int i = 0; i < PUZZLEBORDHEIGHT; i++)
	{
		for (int j = 0; j < PUZZLEBORDWIDTH; j++)
		{
			if (puzzlebord[i][j] == nullptr)
			{
				if (type == BallType::Balls_Max) ball = GetRand(BallType::Almighty_Ball);
				else ball = type;

				puzzlebord[i][j] = BallCreate(ball);
 			}
		}
	}
}

void Puzzle::ResetCursor()
{
	cursor_x = 0;
	cursor_y = 0;
}

void Puzzle::SwapBall(int x_1, int y_1, int x_2, int y_2)
{
	// 選択されたマスのボールを一時的に仮の場所に移す
	BallBase* tempBall = puzzlebord[y_1][x_1];
	// 今回決定が押された位置のボールを選択されたマスに移動する
	puzzlebord[y_1][x_1] = puzzlebord[y_2][x_2];
	// 一時的に映していたボールを今回選択された位置に移動する
	puzzlebord[y_2][x_2] = tempBall;
}
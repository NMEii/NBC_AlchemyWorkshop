#include <iostream>
#include <string>
#include <vector>
#include <map>
using namespace std;

class PotionRecipe
{
private:
	string potionName;
	vector<string> ingredients;

public:
	PotionRecipe(const string& name, const vector<string>& ingredient)
	{
		potionName = name;
		ingredients = ingredient;
	}

	const int GetSize() const { return ingredients.size(); }

	const vector<string>& GetIngredients() const { return ingredients; }	// const &를 안붙이면 겟 할때마다 복사생성자가 호출된다.

	bool operator==(const PotionRecipe& recipe) const
	{
		return potionName == recipe.potionName && ingredients == recipe.ingredients;
	}
};

class AlchemyWorkShop
{
private:
	vector<PotionRecipe> recipes;
	map<string, PotionRecipe> storage;	// map의 선언 map<key타입, value타입> 
public:
	AlchemyWorkShop() 
	{
		 
	}

	void addRecipe(const string& name, const vector<string>& ingredients)
	{
		PotionRecipe potionRecipe(name, ingredients); // 포션 클래스 선언 및 이름과 재료를 넣어 초기화	
		recipes.push_back(potionRecipe);	//	PotionRecipe 클래스 타입 백터에 푸쉬

		storage.emplace(name, potionRecipe);	// map.insert(ket값, value값)
	}
	
	void displayAllRecipes() const
	{
		
		for (const auto& pair : storage)
		{
			
			cout << "name : " << pair.first << ", 재료 : ";
			for (const auto& vec : pair.second.GetIngredients())
			{
				cout << vec << " ";
			}
			cout << endl;
		}

	}

	PotionRecipe searchRecipeByName(const string& name)
	{
		const auto& it = storage.find(name);	// 그냥 find의 결과값이 이터레이터로 감싸져있어서 *로 포장 뜯어서 사용
		if (it == storage.end()) return PotionRecipe("None", vector<string>()); // 못찾으면 end값이랑 같아지고 end는 빈값
		const auto& pair = *it;	

		for (const auto& ingredient : pair.second.GetIngredients())	// ingredient & 안붙이면 스트링 복사생성자 호출 / const 는 수정 불가
		{
			cout << ingredient << endl;
		}
		return pair.second;
	}

	vector<PotionRecipe> searchRecipeByIngredient(const string& ingredient)
	{
		vector<PotionRecipe> result;

		for(const auto& pair : storage)
		{
			const auto& ingredients = pair.second.GetIngredients();

			for (const auto& item : ingredients)
			{
				if (item == ingredient)
				{
					cout << pair.first << endl;
					result.push_back(pair.second);
				}
			}
		}
		return result;
	}
};


int main()
{
	vector<string> ingredients;
	AlchemyWorkShop* potion = new AlchemyWorkShop();



	potion->addRecipe("healing potion", { "버섯", "물" });
	potion->addRecipe("Mana potion", { "별가루", "물" });
	potion->addRecipe("stamina potion", { "허브", "물" });
	potion->addRecipe("strength potion", { "각성가루", "녹용", "황금잉어"});

	potion->displayAllRecipes();

	potion->searchRecipeByName("healing potion");

	
	vector<PotionRecipe> waterRecipes =
		potion->searchRecipeByIngredient("물");

	if (waterRecipes.empty()) // 검색한 재료를 사용한 레시피가 없을 때의 예외처리 + 벡터는 빈값을 가져도 에러가 발생하지 않는다.
	{
		cout << "해당 재료를 사용한 레시피가 없습니다." << endl;
	}
	cout << "물을 사용하는 레시피 수 : "
		<< waterRecipes.size() << endl;

	delete potion;
	return 0;
}
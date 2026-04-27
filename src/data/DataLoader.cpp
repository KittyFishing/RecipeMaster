#include "DataLoader.h"
#include "../entity/Recipe.h"
#include "../entity/Ingredient.h"

// 加载初始数据
void DataLoader::loadInitialData(RecipeRepository* repository) {
    // 1. 番茄炒蛋
    Recipe recipe1 = createRecipe(1, "番茄炒蛋", CuisineType::HOME_STYLE, 
                                   DifficultyLevel::EASY, 15);
    recipe1.addIngredient(Ingredient("番茄", "2个"));
    recipe1.addIngredient(Ingredient("鸡蛋", "3个"));
    recipe1.addIngredient(Ingredient("食用油", "适量"));
    recipe1.addIngredient(Ingredient("盐", "1茶匙"));
    recipe1.addIngredient(Ingredient("白糖", "1/2茶匙"));
    recipe1.addIngredient(Ingredient("葱花", "适量"));
    recipe1.addStep("番茄洗净切块，鸡蛋打散备用");
    recipe1.addStep("热锅凉油，倒入蛋液炒至凝固盛出");
    recipe1.addStep("锅中再加少许油，放入番茄块翻炒");
    recipe1.addStep("番茄出汁后加入炒好的鸡蛋");
    recipe1.addStep("加入盐和糖调味，撒上葱花即可出锅");
    recipe1.setTips("番茄可以先用开水烫一下去皮，口感更好");
    repository->addRecipe(recipe1);
    
    // 2. 宫保鸡丁
    Recipe recipe2 = createRecipe(2, "宫保鸡丁", CuisineType::SICHUAN, 
                                   DifficultyLevel::MEDIUM, 30);
    recipe2.addIngredient(Ingredient("鸡胸肉", "300克"));
    recipe2.addIngredient(Ingredient("花生米", "50克"));
    recipe2.addIngredient(Ingredient("干辣椒", "10个"));
    recipe2.addIngredient(Ingredient("花椒", "1茶匙"));
    recipe2.addIngredient(Ingredient("大葱", "2根"));
    recipe2.addIngredient(Ingredient("姜", "3片"));
    recipe2.addIngredient(Ingredient("蒜", "3瓣"));
    recipe2.addIngredient(Ingredient("生抽", "2汤匙"));
    recipe2.addIngredient(Ingredient("料酒", "1汤匙"));
    recipe2.addIngredient(Ingredient("醋", "1汤匙"));
    recipe2.addIngredient(Ingredient("白糖", "1汤匙"));
    recipe2.addIngredient(Ingredient("淀粉", "适量"));
    recipe2.addStep("鸡胸肉切丁，用料酒、生抽、淀粉腌制15分钟");
    recipe2.addStep("花生米炸熟备用，干辣椒切段");
    recipe2.addStep("调制宫保汁：生抽、醋、糖、淀粉、水调匀");
    recipe2.addStep("热锅凉油，放入鸡丁滑炒至变色盛出");
    recipe2.addStep("锅中留底油，爆香花椒、干辣椒、葱姜蒜");
    recipe2.addStep("倒入鸡丁翻炒，加入宫保汁");
    recipe2.addStep("最后加入花生米，快速翻炒均匀出锅");
    recipe2.setTips("花生米要最后放，保持酥脆口感");
    repository->addRecipe(recipe2);
    
    // 3. 麻婆豆腐
    Recipe recipe3 = createRecipe(3, "麻婆豆腐", CuisineType::SICHUAN, 
                                   DifficultyLevel::MEDIUM, 25);
    recipe3.addIngredient(Ingredient("嫩豆腐", "400克"));
    recipe3.addIngredient(Ingredient("猪肉末", "100克"));
    recipe3.addIngredient(Ingredient("豆瓣酱", "2汤匙"));
    recipe3.addIngredient(Ingredient("花椒粉", "1茶匙"));
    recipe3.addIngredient(Ingredient("蒜末", "1汤匙"));
    recipe3.addIngredient(Ingredient("姜末", "1汤匙"));
    recipe3.addIngredient(Ingredient("生抽", "1汤匙"));
    recipe3.addIngredient(Ingredient("淀粉水", "适量"));
    recipe3.addIngredient(Ingredient("葱花", "适量"));
    recipe3.addStep("豆腐切成2厘米见方的块，用开水焯烫去豆腥味");
    recipe3.addStep("热锅凉油，放入肉末炒至变色");
    recipe3.addStep("加入豆瓣酱、蒜末、姜末炒出红油");
    recipe3.addStep("加入适量清水烧开，放入豆腐");
    recipe3.addStep("加入生抽调味，中小火烧5分钟");
    recipe3.addStep("淋入淀粉水勾芡，轻轻推匀");
    recipe3.addStep("盛盘后撒上花椒粉和葱花");
    recipe3.setTips("豆腐要轻推不要翻炒，以免碎裂");
    repository->addRecipe(recipe3);
    
    // 4. 糖醋排骨
    Recipe recipe4 = createRecipe(4, "糖醋排骨", CuisineType::HOME_STYLE, 
                                   DifficultyLevel::MEDIUM, 45);
    recipe4.addIngredient(Ingredient("猪排骨", "500克"));
    recipe4.addIngredient(Ingredient("白糖", "3汤匙"));
    recipe4.addIngredient(Ingredient("醋", "2汤匙"));
    recipe4.addIngredient(Ingredient("生抽", "2汤匙"));
    recipe4.addIngredient(Ingredient("料酒", "1汤匙"));
    recipe4.addIngredient(Ingredient("番茄酱", "1汤匙"));
    recipe4.addIngredient(Ingredient("姜", "3片"));
    recipe4.addIngredient(Ingredient("葱", "2段"));
    recipe4.addIngredient(Ingredient("白芝麻", "适量"));
    recipe4.addStep("排骨剁成小块，冷水下锅焯水去血沫");
    recipe4.addStep("捞出排骨洗净，沥干水分");
    recipe4.addStep("锅中放油，放入排骨煎至两面金黄");
    recipe4.addStep("加入葱姜、料酒、生抽翻炒均匀");
    recipe4.addStep("加入开水没过排骨，大火烧开转小火炖30分钟");
    recipe4.addStep("加入白糖、醋、番茄酱，大火收汁");
    recipe4.addStep("汁浓时出锅，撒上白芝麻");
    recipe4.setTips("糖醋比例可根据个人口味调整");
    repository->addRecipe(recipe4);
    
    // 5. 清蒸鲈鱼
    Recipe recipe5 = createRecipe(5, "清蒸鲈鱼", CuisineType::CANTONESE, 
                                   DifficultyLevel::MEDIUM, 20);
    recipe5.addIngredient(Ingredient("鲈鱼", "1条（约500克）"));
    recipe5.addIngredient(Ingredient("葱", "3根"));
    recipe5.addIngredient(Ingredient("姜", "1块"));
    recipe5.addIngredient(Ingredient("蒸鱼豉油", "3汤匙"));
    recipe5.addIngredient(Ingredient("料酒", "1汤匙"));
    recipe5.addIngredient(Ingredient("食用油", "2汤匙"));
    recipe5.addStep("鲈鱼去鳞去内脏洗净，两面划几刀");
    recipe5.addStep("鱼身抹料酒，放入姜片腌制10分钟");
    recipe5.addStep("葱切丝，姜切丝备用");
    recipe5.addStep("水开后放入鱼，大火蒸8-10分钟");
    recipe5.addStep("取出倒掉盘中汤汁，铺上葱姜丝");
    recipe5.addStep("淋上蒸鱼豉油，浇上热油即可");
    recipe5.setTips("蒸鱼时间根据鱼的大小调整，不要蒸太久");
    repository->addRecipe(recipe5);
    
    // 6. 红烧肉
    Recipe recipe6 = createRecipe(6, "红烧肉", CuisineType::HOME_STYLE, 
                                   DifficultyLevel::HARD, 90);
    recipe6.addIngredient(Ingredient("五花肉", "500克"));
    recipe6.addIngredient(Ingredient("冰糖", "30克"));
    recipe6.addIngredient(Ingredient("生抽", "2汤匙"));
    recipe6.addIngredient(Ingredient("老抽", "1汤匙"));
    recipe6.addIngredient(Ingredient("料酒", "2汤匙"));
    recipe6.addIngredient(Ingredient("八角", "2个"));
    recipe6.addIngredient(Ingredient("桂皮", "1小块"));
    recipe6.addIngredient(Ingredient("葱", "2段"));
    recipe6.addIngredient(Ingredient("姜", "3片"));
    recipe6.addStep("五花肉切成3厘米见方的块，冷水下锅焯水");
    recipe6.addStep("捞出沥干，锅中不放油，放入肉块煸出油脂");
    recipe6.addStep("肉块盛出，锅中留少许油，放入冰糖炒糖色");
    recipe6.addStep("糖色呈琥珀色时放入肉块翻炒上色");
    recipe6.addStep("加入葱姜、八角、桂皮炒香");
    recipe6.addStep("加入料酒、生抽、老抽翻炒均匀");
    recipe6.addStep("加入开水没过肉块，大火烧开转小火炖60分钟");
    recipe6.addStep("大火收汁至浓稠即可出锅");
    recipe6.setTips("炒糖色要小火，避免炒糊发苦");
    repository->addRecipe(recipe6);
    
    // 7. 酸辣土豆丝
    Recipe recipe7 = createRecipe(7, "酸辣土豆丝", CuisineType::SICHUAN, 
                                   DifficultyLevel::EASY, 15);
    recipe7.addIngredient(Ingredient("土豆", "2个"));
    recipe7.addIngredient(Ingredient("干辣椒", "5个"));
    recipe7.addIngredient(Ingredient("花椒", "1茶匙"));
    recipe7.addIngredient(Ingredient("蒜", "3瓣"));
    recipe7.addIngredient(Ingredient("醋", "2汤匙"));
    recipe7.addIngredient(Ingredient("盐", "1茶匙"));
    recipe7.addIngredient(Ingredient("葱", "适量"));
    recipe7.addStep("土豆去皮切丝，用清水冲洗去除淀粉");
    recipe7.addStep("土豆丝泡水10分钟，沥干水分");
    recipe7.addStep("蒜切片，干辣椒切段，葱切段");
    recipe7.addStep("热锅凉油，爆香花椒、干辣椒、蒜片");
    recipe7.addStep("放入土豆丝大火快速翻炒");
    recipe7.addStep("加入盐、醋调味，撒上葱段出锅");
    recipe7.setTips("土豆丝要切均匀，大火快炒保持脆爽");
    repository->addRecipe(recipe7);
    
    // 8. 蛋炒饭
    Recipe recipe8 = createRecipe(8, "蛋炒饭", CuisineType::HOME_STYLE, 
                                   DifficultyLevel::EASY, 10);
    recipe8.addIngredient(Ingredient("米饭", "1碗"));
    recipe8.addIngredient(Ingredient("鸡蛋", "2个"));
    recipe8.addIngredient(Ingredient("火腿肠", "1根"));
    recipe8.addIngredient(Ingredient("胡萝卜", "1/4根"));
    recipe8.addIngredient(Ingredient("青豆", "适量"));
    recipe8.addIngredient(Ingredient("葱", "1根"));
    recipe8.addIngredient(Ingredient("盐", "1茶匙"));
    recipe8.addIngredient(Ingredient("生抽", "1汤匙"));
    recipe8.addIngredient(Ingredient("食用油", "适量"));
    recipe8.addStep("鸡蛋打散，火腿肠切丁，胡萝卜切丁，葱切葱花");
    recipe8.addStep("热锅凉油，倒入蛋液炒散盛出");
    recipe8.addStep("锅中再加少许油，放入胡萝卜丁、青豆翻炒");
    recipe8.addStep("加入米饭，用铲子压散翻炒均匀");
    recipe8.addStep("加入火腿肠丁、鸡蛋碎翻炒");
    recipe8.addStep("加入盐、生抽调味，撒上葱花出锅");
    recipe8.setTips("用隔夜饭炒效果更好，饭粒分明");
    repository->addRecipe(recipe8);
    
    // 9. 西红柿牛腩
    Recipe recipe9 = createRecipe(9, "西红柿牛腩", CuisineType::HOME_STYLE, 
                                   DifficultyLevel::MEDIUM, 120);
    recipe9.addIngredient(Ingredient("牛腩", "500克"));
    recipe9.addIngredient(Ingredient("西红柿", "3个"));
    recipe9.addIngredient(Ingredient("洋葱", "1个"));
    recipe9.addIngredient(Ingredient("姜", "1块"));
    recipe9.addIngredient(Ingredient("葱", "2根"));
    recipe9.addIngredient(Ingredient("八角", "2个"));
    recipe9.addIngredient(Ingredient("料酒", "2汤匙"));
    recipe9.addIngredient(Ingredient("生抽", "2汤匙"));
    recipe9.addIngredient(Ingredient("盐", "适量"));
    recipe9.addIngredient(Ingredient("白糖", "1茶匙"));
    recipe9.addStep("牛腩切块，冷水下锅焯水去血沫");
    recipe9.addStep("西红柿切块，洋葱切块，姜切片");
    recipe9.addStep("热锅凉油，放入洋葱、姜片、八角炒香");
    recipe9.addStep("放入牛腩翻炒至表面微黄");
    recipe9.addStep("加入料酒、生抽翻炒均匀");
    recipe9.addStep("加入开水没过牛腩，大火烧开转小火炖90分钟");
    recipe9.addStep("加入西红柿块，继续炖30分钟");
    recipe9.addStep("加盐、糖调味，撒上葱花出锅");
    recipe9.setTips("牛腩要炖够时间才会软烂");
    repository->addRecipe(recipe9);
    
    // 10. 蒜蓉西兰花
    Recipe recipe10 = createRecipe(10, "蒜蓉西兰花", CuisineType::HOME_STYLE, 
                                    DifficultyLevel::EASY, 10);
    recipe10.addIngredient(Ingredient("西兰花", "1颗"));
    recipe10.addIngredient(Ingredient("蒜", "5瓣"));
    recipe10.addIngredient(Ingredient("生抽", "1汤匙"));
    recipe10.addIngredient(Ingredient("蚝油", "1汤匙"));
    recipe10.addIngredient(Ingredient("盐", "1/2茶匙"));
    recipe10.addIngredient(Ingredient("食用油", "适量"));
    recipe10.addStep("西兰花切成小朵，用盐水浸泡10分钟");
    recipe10.addStep("蒜剁成蒜蓉备用");
    recipe10.addStep("锅中烧水，水开后放入西兰花焯水1分钟");
    recipe10.addStep("捞出过凉水，沥干水分");
    recipe10.addStep("热锅凉油，放入一半蒜蓉爆香");
    recipe10.addStep("放入西兰花快速翻炒");
    recipe10.addStep("加入生抽、蚝油、盐调味");
    recipe10.addStep("撒上剩余蒜蓉，翻炒均匀出锅");
    recipe10.setTips("焯水时加少许油，西兰花颜色更翠绿");
    repository->addRecipe(recipe10);
}

// 辅助函数：创建菜谱
Recipe DataLoader::createRecipe(int id, const std::string& name, CuisineType cuisine,
                                 DifficultyLevel difficulty, int timeMinutes) {
    return Recipe(id, name, cuisine, difficulty, timeMinutes);
}

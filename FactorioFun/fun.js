const fs = require("fs");

// From https://github.com/kevinta893/factorio-recipes-json
const recipes = JSON.parse(fs.readFileSync("recipes.json"));

const groupBy = (xs, key) => {
  return xs.reduce(function (rv, x) {
    (rv[x[key]] = rv[x[key]] || []).push(x);
    return rv;
  }, {});
};

const itemById = (id) => {
  return recipes.filter((recipe) => recipe.id === id)[0];
};

const composite = (item) => item.recipe.ingredients.length > 0;
const primitive = (item) => item.recipe.ingredients.length == 0;

const followIngredients = (item) =>
  item.recipe.ingredients.map((ingredient) => itemById(ingredient.id));

const combineSameMaterials = (list) =>
  Object.entries(groupBy(list, "id")).map(([key, values]) => ({
    ...values[0],
    amount: values.reduce((acc, val) => acc + val.amount, 0),
  }));

// const recurseTotalResources = (item) => {
//   if (primitive(item)) {
//     return [{ id: item.id, amount: 1 }];
//   } else {
//     const ingredients = item.recipe.ingredients;
//     const ingredientItems = followIngredients(item);
//     return ingredientItems
//       .map((ingredientItem) => recurseTotalResources(ingredientItem))
//       .map((res, index) => {
//         console.log("RES", res)
//         return { ...res, amount: res.amount * ingredients[index].amount };
//       })
//       .flat();
//   }
// };

// const totalResources = (id) => {
//   return recurseTotalResources(itemById(id));
// };

const resolveIngredients = (id) => {
  const item = itemById(id);
  if (primitive(item)) {
    return [{ ...item, resolvedIngredients: [] }];
  } else {
    return {
      ...item,
      resolvedIngredients: item.recipe.ingredients.map((ingredient) => ({
        ...ingredient,
        ...resolveIngredients(ingredient.id),
      })),
    };
  }
}



console.log(resolveIngredients("advanced-circuit"));

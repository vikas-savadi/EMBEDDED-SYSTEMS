import numpy as np

from sklearn.datasets import load_iris
from sklearn.model_selection import train_test_split
from sklearn.tree import DecisionTreeClassifier
from sklearn.tree import export_text
from sklearn.tree import _tree

# Load Iris dataset
irisData = load_iris()

inputs = irisData.data
targets = irisData.target

featureList = irisData.feature_names
speciesNames = irisData.target_names

# Split the dataset
trainInputs, testInputs, trainTargets, testTargets = train_test_split(
    inputs,
    targets,
    test_size=0.2,
    random_state=42
)

# Create and train the Decision Tree
decisionModel = DecisionTreeClassifier(
    max_depth=4,
    random_state=42
)

decisionModel.fit(trainInputs, trainTargets)

accuracy = decisionModel.score(testInputs, testTargets)

print(f"Model Accuracy: {accuracy:.2f}")
print(export_text(decisionModel, feature_names=featureList))


# Convert trained tree into ESP32-compatible C code
def generate_c_code(model, features):

    treeData = model.tree_

    featureLookup = [
        features[index] if index != _tree.TREE_UNDEFINED else "unknown"
        for index in treeData.feature
    ]

    outputLines = []

    variableMap = {
        "sepal length (cm)": "sepalLength",
        "sepal width (cm)": "sepalWidth",
        "petal length (cm)": "petalLength",
        "petal width (cm)": "petalWidth",
    }

    def build(nodeIndex, level):

        spacing = "    " * level

        if treeData.feature[nodeIndex] != _tree.TREE_UNDEFINED:

            feature = featureLookup[nodeIndex]
            limit = treeData.threshold[nodeIndex]
            variable = variableMap[feature]

            outputLines.append(
                f"{spacing}if ({variable} <= {limit:.2f}) {{"
            )

            build(treeData.children_left[nodeIndex], level + 1)

            outputLines.append(f"{spacing}}} else {{")

            build(treeData.children_right[nodeIndex], level + 1)

            outputLines.append(f"{spacing}}}")

        else:

            predictedClass = np.argmax(treeData.value[nodeIndex])

            outputLines.append(
                f'{spacing}return "{speciesNames[predictedClass]}";'
            )

    build(0, 1)

    return "\n".join(outputLines)


# Generate decision rules
generatedCode = generate_c_code(decisionModel, featureList)

# Save to header file
with open("iris_tree.h", "w") as headerFile:
    headerFile.write(generatedCode)

print("Decision tree exported to iris_tree.h")
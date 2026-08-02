import numpy as np
import tensorflow as tf
from tensorflow import keras

from sklearn.datasets import load_iris
from sklearn.model_selection import train_test_split
from sklearn.preprocessing import StandardScaler

# Load Iris dataset
dataset = load_iris()
features = dataset.data
labels = dataset.target

# Split dataset into training and testing sets
trainX, testX, trainY, testY = train_test_split(
    features,
    labels,
    test_size=0.2,
    random_state=42
)

# Standardize the data
normalizer = StandardScaler()

trainX = normalizer.fit_transform(trainX)
testX = normalizer.transform(testX)

# Create neural network
network = keras.Sequential([
    keras.layers.Input(shape=(4,)),
    keras.layers.Dense(8, activation="relu"),
    keras.layers.Dense(3, activation="softmax")
])

# Compile model
network.compile(
    optimizer="adam",
    loss="sparse_categorical_crossentropy",
    metrics=["accuracy"]
)

# Train model
network.fit(trainX, trainY, epochs=100, verbose=0)

# Evaluate model
testLoss, testAccuracy = network.evaluate(testX, testY, verbose=0)

print(f"Test Accuracy: {testAccuracy:.2f}")

# Retrieve trained weights
hiddenWeights, hiddenBias = network.layers[0].get_weights()
outputWeights, outputBias = network.layers[1].get_weights()

# Function to convert NumPy arrays into C arrays
def export_array(arrayName, values):
    flattened = values.ravel()

    arrayString = ", ".join(f"{value:.6f}" for value in flattened)

    return f"const float {arrayName}[{len(flattened)}] = {{{arrayString}}};"

# Write parameters to header file
with open("iris_weights.h", "w") as headerFile:

    headerFile.write(export_array("W1", hiddenWeights) + "\n")
    headerFile.write(export_array("b1", hiddenBias) + "\n")
    headerFile.write(export_array("W2", outputWeights) + "\n")
    headerFile.write(export_array("b2", outputBias) + "\n")

    headerFile.write(export_array("scaler_mean", normalizer.mean_) + "\n")
    headerFile.write(export_array("scaler_scale", normalizer.scale_) + "\n")

print("Model parameters exported to iris_weights.h")
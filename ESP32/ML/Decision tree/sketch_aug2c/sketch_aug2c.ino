#include "tree_model.h"

// Class labels
const char* speciesList[] =
{
    "Iris Setosa",
    "Iris Versicolor",
    "Iris Virginica"
};

// Decision Tree prediction
int classifyFlower(float sample[])
{
    // Normalize the input values
    float normalized[4];

    for (int i = 0; i < 4; i++)
    {
        normalized[i] = (sample[i] - MEAN[i]) / SCALE[i];
    }

    // Start traversal from the root node
    int currentNode = 0;

    while (tree_children_left[currentNode] != -1)
    {
        int featureIndex = tree_feature[currentNode];
        float limit = tree_threshold[currentNode];

        if (normalized[featureIndex] <= limit)
        {
            currentNode = tree_children_left[currentNode];
        }
        else
        {
            currentNode = tree_children_right[currentNode];
        }
    }

    return tree_class[currentNode];
}

void setup()
{
    Serial.begin(115200);

    while (!Serial);

    Serial.println();
    Serial.println("========== ESP32 IRIS CLASSIFIER ==========");
    Serial.println("Enter the following values:");
    Serial.println("Sepal Length, Sepal Width, Petal Length, Petal Width");
    Serial.println("Example:");
    Serial.println("5.1,3.5,1.4,0.2");
    Serial.println("===========================================");
}

void loop()
{
    if (!Serial.available())
    {
        return;
    }

    String inputLine = Serial.readStringUntil('\n');
    inputLine.trim();

    float sample[4];

    int valueCount = 0;
    int startPos = 0;

    for (int i = 0; i <= inputLine.length() && valueCount < 4; i++)
    {
        if (i == inputLine.length() || inputLine.charAt(i) == ',')
        {
            sample[valueCount] =
                inputLine.substring(startPos, i).toFloat();

            valueCount++;
            startPos = i + 1;
        }
    }

    if (valueCount == 4)
    {
        int result = classifyFlower(sample);

        Serial.print("Predicted Class: ");
        Serial.println(speciesList[result]);
    }
    else
    {
        Serial.println("Invalid input. Enter exactly four comma-separated values.");
    }

    Serial.println();
    Serial.println("Enter next sample:");
}
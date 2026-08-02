// Replace these placeholder arrays with the values from iris_weights.h
const float W1[32] = { /* 4 x 8 weights */ };
const float B1[8]  = { /* Hidden layer biases */ };

const float W2[24] = { /* 8 x 3 weights */ };
const float B2[3]  = { /* Output layer biases */ };

const float meanValues[4]  = { /* StandardScaler mean */ };
const float scaleValues[4] = { /* StandardScaler scale */ };

const char *flowerNames[] =
{
    "Setosa",
    "Versicolor",
    "Virginica"
};

// ReLU activation
float activateReLU(float value)
{
    return (value > 0.0f) ? value : 0.0f;
}

// Neural network inference
int classify(float sample[])
{
    float normalized[4];

    // Normalize input
    for (int i = 0; i < 4; i++)
    {
        normalized[i] = (sample[i] - meanValues[i]) / scaleValues[i];
    }

    // Hidden layer
    float hiddenLayer[8];

    for (int neuron = 0; neuron < 8; neuron++)
    {
        float total = B1[neuron];

        for (int feature = 0; feature < 4; feature++)
        {
            total += normalized[feature] * W1[feature * 8 + neuron];
        }

        hiddenLayer[neuron] = activateReLU(total);
    }

    // Output layer
    float outputLayer[3];

    for (int neuron = 0; neuron < 3; neuron++)
    {
        float total = B2[neuron];

        for (int hidden = 0; hidden < 8; hidden++)
        {
            total += hiddenLayer[hidden] * W2[hidden * 3 + neuron];
        }

        outputLayer[neuron] = total;
    }

    // Find class with highest score
    int prediction = 0;

    for (int i = 1; i < 3; i++)
    {
        if (outputLayer[i] > outputLayer[prediction])
        {
            prediction = i;
        }
    }

    return prediction;
}

void setup()
{
    Serial.begin(115200);

    Serial.println("Enter:");
    Serial.println("Sepal Length, Sepal Width, Petal Length, Petal Width");
}

void loop()
{
    if (!Serial.available())
    {
        return;
    }

    String inputLine = Serial.readStringUntil('\n');

    float sample[4];
    int valueIndex = 0;
    int beginPos = 0;

    for (int pos = 0; pos <= inputLine.length(); pos++)
    {
        if (pos == inputLine.length() || inputLine.charAt(pos) == ',')
        {
            sample[valueIndex] =
                inputLine.substring(beginPos, pos).toFloat();

            valueIndex++;
            beginPos = pos + 1;

            if (valueIndex == 4)
                break;
        }
    }

    if (valueIndex == 4)
    {
        int species = classify(sample);

        Serial.print("Prediction: ");
        Serial.println(flowerNames[species]);
    }
    else
    {
        Serial.println("Invalid input. Enter four comma-separated values.");
    }

    Serial.println();
    Serial.println("Enter next sample:");
}
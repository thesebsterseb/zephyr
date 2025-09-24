#include "model.hpp"
#include "tensorflow/lite/micro/micro_interpreter.h"
#include "tensorflow/lite/micro/micro_mutable_op_resolver.h"
#include "tensorflow/lite/micro/micro_log.h"

#include "tensorflow/lite/schema/schema_generated.h"
#include <tensorflow/lite/micro/kernels/micro_ops.h>

#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/device.h>

/* GPIO pins on nRF52840 DK */
// #define GPIO_NODE DT_NODELABEL(gpio0)
// #define OUTPUT_PIN 2    // P0.02 - output pin
#define INFERENCE_GPIO_NODE DT_ALIAS(gpioinferencepin)

static const struct gpio_dt_spec gpioinferencepin = GPIO_DT_SPEC_GET(INFERENCE_GPIO_NODE, gpios);

namespace {
	const tflite::Model *model = nullptr;
	tflite::MicroInterpreter *interpreter = nullptr;
	constexpr int kTensorArenaSize = 230 * 1024;
	uint8_t tensor_arena[kTensorArenaSize];
}

// Helper function to create and configure op resolver
tflite::MicroMutableOpResolver<37>* create_op_resolver() {
	using KeywordOpResolver = tflite::MicroMutableOpResolver<37>;
	KeywordOpResolver* op_resolver = new KeywordOpResolver();
	
	op_resolver->AddFullyConnected();
	op_resolver->AddReshape();
	op_resolver->AddSoftmax();
	op_resolver->AddLeakyRelu();
	op_resolver->AddRelu();
	op_resolver->AddTanh();
	op_resolver->AddTranspose();
	op_resolver->AddSlice();
	op_resolver->AddGather();
	op_resolver->AddMul();
	op_resolver->AddPack();
	op_resolver->AddSum();
	op_resolver->AddQuantize();
	op_resolver->AddDequantize();
	op_resolver->AddDepthwiseConv2D();
	op_resolver->AddMaxPool2D();
	op_resolver->AddAdd();
	op_resolver->AddConv2D();
	op_resolver->AddSquaredDifference();
	op_resolver->AddRsqrt();
	op_resolver->AddSub();
	op_resolver->AddSqrt();
	op_resolver->AddSquare();
	op_resolver->AddMean();
	op_resolver->AddReduceMax();
	op_resolver->AddAveragePool2D();
	op_resolver->AddExpandDims();
	op_resolver->AddShape();
	op_resolver->AddConcatenation();
	op_resolver->AddLogistic();
	op_resolver->AddPad();
	op_resolver->AddSplit();
	op_resolver->AddLog();
	op_resolver->AddSplitV();
	op_resolver->AddFloorDiv();
	op_resolver->AddStridedSlice();
	op_resolver->AddMaximum();
	
	return op_resolver;
}

int main(void)
{
	k_sleep(K_SECONDS(3));

	int ret;

	if (!gpio_is_ready_dt(&gpioinferencepin)) {
		return 0;
	}
	ret = gpio_pin_configure_dt(&gpioinferencepin, GPIO_OUTPUT_ACTIVE);


	if (ret < 0) {
		return 0;
	}

	// ==================== FIRST MODEL SETUP AND INFERENCE ====================
	printk("Setting up first model...\n");
	
	model = tflite::GetModel(g_model);
	if (model->version() != TFLITE_SCHEMA_VERSION) {
		printk("Model version mismatch\n");
		return -1;
	}

	auto* op_resolver_1 = create_op_resolver();
	static tflite::MicroInterpreter static_interpreter_1(model, *op_resolver_1, tensor_arena, kTensorArenaSize, nullptr, nullptr);
	interpreter = &static_interpreter_1;

	TfLiteStatus allocate_status = interpreter->AllocateTensors();
	if (allocate_status != kTfLiteOk) {
		printk("AllocateTensors() failed for first model\n");
		return -1;
	}
	
	while(1)
	{
		printk("Running inference...\n");
		//pin_state = 1;
		ret = gpio_pin_set_dt(&gpioinferencepin,1);
		if (ret < 0) {
			printk("Error setting output pin: %d\n", ret);
			return ret;
		}

		int64_t inference_time_stamp = k_uptime_get();
		
		TfLiteStatus invoke_status = interpreter->Invoke();
		if (invoke_status != kTfLiteOk) {
			printk("First invoke failed\n");
			return -1;
		}

		int64_t inference_time = k_uptime_delta(&inference_time_stamp);

		//pin_state = 0;
		ret = gpio_pin_set_dt(&gpioinferencepin,0);
		if (ret < 0) {
			printk("Error setting output pin: %d\n", ret);
			return ret;
		}
		
		printk("inference completed successfully\n");
		printk("inference execution time: %d ms\n", (int32_t)inference_time);
		k_sleep(K_MSEC(100));
	}

	return 0;
}

#define TOTAL_SAMPLE 3

struct SMA{
	int16_t window[TOTAL_SAMPLE];
	void add(int16_t val){
		int w2 = window[2];
		int w1 = window[1];
		int w0 = window[0];

		window[2] = val;
		window[1] = w2;
		window[0] = w1;
	};
	int16_t getSMA(){
		int16_t sum = 0;
		for (size_t i = 0; i < TOTAL_SAMPLE; ++i)
			sum += window[i];
		return window[0] + window[1] + window[2] / TOTAL_SAMPLE;
	}

};


const int ADC_TOI  = 3800; // Bịt quang trở (tối) -> ADC cao -> Mức sáng = 00
const int ADC_SANG = 220;  // Thả quang trở (sáng phòng ~165) -> ADC thấp -> Mức sáng = 09
const unsigned long CHU_KY_DO_MS = 250;

const byte MA_SO[10] = {
  0xC0, 0xF9, 0xA4, 0xB0, 0x99,
  0x92, 0x82, 0xF8, 0x80, 0x90
};

unsigned long lanDoTruoc = 0;

void hienThiMucSang(int mucSang) {
  int hangChuc = mucSang / 10;
  int hangDonVi = mucSang % 10;

  digitalWrite(LOAD_PIN, LOW);
  shiftOut(SDI_PIN, SCLK_PIN, MSBFIRST, MA_SO[hangDonVi]);
  shiftOut(SDI_PIN, SCLK_PIN, MSBFIRST, MA_SO[hangChuc]);
  digitalWrite(LOAD_PIN, HIGH);
}

void ldrSetup() {
  analogReadResolution(12);

  pinMode(SDI_PIN, OUTPUT);
  pinMode(SCLK_PIN, OUTPUT);
  pinMode(LOAD_PIN, OUTPUT);

  digitalWrite(SCLK_PIN, LOW);
  digitalWrite(LOAD_PIN, HIGH);
  hienThiMucSang(0);
}

void ldrLoop() {
  unsigned long bayGio = millis();
  if (bayGio - lanDoTruoc < CHU_KY_DO_MS) {
    return;
  }
  lanDoTruoc = bayGio;

  int adc = analogRead(LDR_PIN);
  int mucSang = constrain(map(adc, ADC_TOI, ADC_SANG, 0, 9), 0, 9);

  hienThiMucSang(mucSang);

}

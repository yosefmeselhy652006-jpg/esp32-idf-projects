مشاريع بوردين — ESP32 (Sender + Receiver)
========================================
كل بروتوكول بقى له مشروعين: بورد 1 (Sender) وبورد 2 (Receiver).
البورد 1 بتبعت 1 ثم 0 كل ثانية، والبورد 2 بتستقبل وتنوّر الـ LED اللي على GPIO2.

المشاريع:
  uart_sender    / uart_receiver      UART بسلكين
  i2c_sender     / i2c_receiver       I2C (Master / Slave)
  spi_sender     / spi_receiver       SPI (Master / Slave)
  espnow_sender  / espnow_receiver    ESP-NOW بدون أسلاك

التوصيل بين البوردين:
  UART     GPIO17 (TX) -> GPIO16 (RX)  +  سلك GND مشترك
  I2C      GPIO21 (SDA) -> GPIO21  و  GPIO22 (SCL) -> GPIO22  +  سلك GND مشترك
  SPI      GPIO23 (MOSI) -> GPIO23  و  GPIO18 (SCK) -> GPIO18  و  GPIO5 (CS) -> GPIO5  +  سلك GND مشترك
  ESP-NOW  مفيش أسلاك — بس لازم تحط عنوان MAC بتاع البورد التانية في كود الـ sender

خطوات التشغيل (لكل بورد لوحدها):
  1) افتح فولدر المشروع في VS Code (ESP-IDF)
  2) idf.py set-target esp32
  3) idf.py build
  4) وصّل البورد واعرف رقم الكوم، وبعدها: idf.py -p COMx flash monitor
  5) اعمل نفس الخطوات في المشروع التاني على البورد التانية

ملاحظات مهمة:
  - سلك GND بين البوردين مهم جداً في UART و I2C و SPI. من غيره مش هيشتغل.
  - I2C: البورد التانية (Slave) عنوانها 0x08. لو ظهر "send failed" راجع الأسلاك والـ GND.
  - SPI: البورد 1 هي اللي بتطلّع الـ clock، والبورد 2 بتستنى البيانات على CS.
  - ESP-NOW: شغّل espnow_receiver الأول، خد عنوان MAC من الـ Serial، وحطه في peer_mac
    في espnow_sender/main/main.c، وبعدها اعمل build للـ sender.
  - البوردين لازم يكونوا على نفس القناة (الكود بيحط القناة 1 في الاتنين).
  - Wokwi بيحاكي بورد واحد بس، فالمشاريع دي محتاجة بوردين حقيقيين.
  - الكود مش متجرب على بورد حقيقي. لو طلع أي خطأ في البناء ابعت صورة الخطأ.

ESP-IDF projects (target esp32): gpio_blink, uart_loopback, i2c_lcd, spi_595
Per project: idf.py set-target esp32 ; idf.py build ; idf.py -p COMx flash monitor
Wokwi: copy the diagram.json from the Wokwi guide into the project root, then F1 > Wokwi: Start Simulator.
Not compiled by the author.

=== مشاريع بوردين (بورد يبعت لبورد) ===
uart_sender / uart_receiver
i2c_sender / i2c_receiver
spi_sender / spi_receiver
espnow_sender / espnow_receiver
كل بروتوكول: بورد 1 بتبعت 1 و 0، وبورد 2 بتستقبل وتنوّر LED على GPIO2.
التوصيل بالتفصيل وخطوات التشغيل في README_two_board.txt

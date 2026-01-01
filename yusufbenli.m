%% Arduino bağlantısı
a = arduino('COM3','Uno','Libraries',{'DHT','I2C'});

%% DHT11 ve LED pinleri
dhtSensor = addon(a,'DHT11',2); % DHT11 sensörünü 2. pine bağladık
LED_MAVI = 'D3';
LED_KIRMIZI = 'D4';
LED_YESIL = 'D5';

%% Döngü
while true
    % Sıcaklık ve nem oku
    sicaklik = readTemperature(dhtSensor); % °C
    nem = readHumidity(dhtSensor); % %
    
    % Sensör hatası kontrolü
    if isnan(sicaklik) || isnan(nem)
        fprintf('Sensor error!\n');
        pause(2);
        continue
    end
    
    % MATLAB ekranında göster
    fprintf('Sicaklik: %.1f C | Nem: %.1f %%\n', sicaklik, nem);
    
    % LED kontrolü
    if sicaklik < 25
        writeDigitalPin(a, LED_MAVI, 1);
        writeDigitalPin(a, LED_KIRMIZI, 0);
        writeDigitalPin(a, LED_YESIL, 0);
    elseif sicaklik > 25
        writeDigitalPin(a, LED_MAVI, 0);
        writeDigitalPin(a, LED_KIRMIZI, 1);
        writeDigitalPin(a, LED_YESIL, 0);
    else % sicaklik == 25
        writeDigitalPin(a, LED_MAVI, 0);
        writeDigitalPin(a, LED_KIRMIZI, 0);
        writeDigitalPin(a, LED_YESIL, 1);
    end
    
    pause(2); % 2 saniye bekle
end

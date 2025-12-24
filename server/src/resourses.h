const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <meta charset="UTF-8">
  <title>ESP32 DHT11</title>
  <style>
    .led {
      width: 30px;
      height: 30px;
      border-radius: 50%;
      background-color: gray;
      display: inline-block;
      margin-left: 10px;
    }
    .led.on {
      background-color: red;
    }
  </style>
</head>
<body>
  <h1>ESP32 DHT11 Sensor</h1>
  <p>Температура: <span id="temperature">--</span> °C</p>
  <p>Вологість: <span id="humidity">--</span> %</p>
  <p>Температура > поріг: <span class="led" id="led"></span></p>
  <p>Поріг спрацювання реле (°C): <input type="number" id="threshold" value="26" step="0.1">
  <button onclick="setThreshold()">Застосувати</button></p>

  <script>
    function setThreshold() {
      const value = document.getElementById('threshold').value;
      fetch(`/setThreshold?value=${value}`)
        .then(resp => resp.text())
        .then(data => console.log('Поріг оновлено'))
        .catch(err => console.error(err));
    }

    async function updateSensor() {
      try {
        const response = await fetch('/sensor');
        const data = await response.json();

        document.getElementById('temperature').textContent = data.temperature ?? '--';
        document.getElementById('humidity').textContent = data.humidity ?? '--';

        const led = document.getElementById('led');
        const threshold = parseFloat(document.getElementById('threshold').value);
        if (data.temperature !== null && data.temperature >= threshold) {
          led.classList.add('on');
        } else {
          led.classList.remove('on');
        }
      } catch (err) {
        console.error('Помилка при отриманні даних сенсора', err);
      }
    }

    setInterval(updateSensor, 1000);
    updateSensor();
  </script>
</body>
</html>
)rawliteral";

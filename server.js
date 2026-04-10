const express = require('express');
const http = require('http');
const { Server } = require('socket.io');
const fs = require('fs');
const path = require('path');

const app = express();
const server = http.createServer(app);
const io = new Server(server);

app.use(express.json());
app.use(express.static('public'));

const LOG_FILE = path.join(__dirname, 'seizures_log.json');

// استلام البيانات من ESP32
app.post('/update-sensor', (req, res) => {
    const data = req.body;
    data.time = new Date().toLocaleString('ar-EG');

    // 1. بث البيانات فوراً للمتصفح
    io.emit('realtime-data', data);

    // 2. التخزين في ملف JSON عند حدوث نوبة فقط
    if (data.isSeizure) {
        let logs = [];
        if (fs.existsSync(LOG_FILE)) {
            logs = JSON.parse(fs.readFileSync(LOG_FILE));
        }
        logs.push(data);
        fs.writeFileSync(LOG_FILE, JSON.stringify(logs, null, 2));
        console.log("New Seizure Logged!");
    }

    res.status(200).send("Data Received");
});

server.listen(3000, () => console.log('Server running on http://localhost:3000'));
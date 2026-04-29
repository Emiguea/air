const API_BASE = '';

let charts = {};
let refreshTimer = null;
let currentTimeRange = 24;
let thresholds = {
    temperature: 35,
    humidity: 80,
    ch2o: 0.08,
    pm25: 75
};

function initCharts() {
    charts.tempHumidity = echarts.init(document.getElementById('tempHumidityChart'));
    charts.ch2oPm25 = echarts.init(document.getElementById('ch2oPm25Chart'));
    charts.composite = echarts.init(document.getElementById('compositeChart'));
    
    window.addEventListener('resize', () => {
        Object.values(charts).forEach(chart => chart.resize());
    });
}

function updateTempHumidityChart(data) {
    const option = {
        backgroundColor: 'transparent',
        tooltip: {
            trigger: 'axis',
            backgroundColor: 'rgba(26, 26, 46, 0.9)',
            borderColor: 'rgba(255, 255, 255, 0.1)',
            textStyle: { color: '#fff' }
        },
        legend: {
            data: ['温度', '湿度'],
            textStyle: { color: '#8892b0' },
            top: 0
        },
        grid: {
            left: '3%',
            right: '4%',
            bottom: '3%',
            top: '15%',
            containLabel: true
        },
        xAxis: {
            type: 'category',
            boundaryGap: false,
            data: data.timestamps,
            axisLine: { lineStyle: { color: 'rgba(255,255,255,0.1)' } },
            axisLabel: { color: '#8892b0', rotate: 45 }
        },
        yAxis: [
            {
                type: 'value',
                name: '温度 (°C)',
                position: 'left',
                axisLine: { lineStyle: { color: 'rgba(255,255,255,0.1)' } },
                axisLabel: { color: '#8892b0' },
                splitLine: { lineStyle: { color: 'rgba(255,255,255,0.05)' } }
            },
            {
                type: 'value',
                name: '湿度 (%)',
                position: 'right',
                axisLine: { lineStyle: { color: 'rgba(255,255,255,0.1)' } },
                axisLabel: { color: '#8892b0' },
                splitLine: { show: false }
            }
        ],
        series: [
            {
                name: '温度',
                type: 'line',
                smooth: true,
                data: data.temperatures,
                lineStyle: { color: '#ff6b6b', width: 2 },
                areaStyle: {
                    color: new echarts.graphic.LinearGradient(0, 0, 0, 1, [
                        { offset: 0, color: 'rgba(255, 107, 107, 0.3)' },
                        { offset: 1, color: 'rgba(255, 107, 107, 0.01)' }
                    ])
                },
                markLine: {
                    silent: true,
                    lineStyle: { color: '#ffaa00', type: 'dashed' },
                    data: [{ yAxis: thresholds.temperature, name: '阈值' }],
                    label: { color: '#ffaa00', formatter: '阈值 {c}°C' }
                }
            },
            {
                name: '湿度',
                type: 'line',
                smooth: true,
                yAxisIndex: 1,
                data: data.humidities,
                lineStyle: { color: '#4ecdc4', width: 2 },
                areaStyle: {
                    color: new echarts.graphic.LinearGradient(0, 0, 0, 1, [
                        { offset: 0, color: 'rgba(78, 205, 196, 0.3)' },
                        { offset: 1, color: 'rgba(78, 205, 196, 0.01)' }
                    ])
                },
                markLine: {
                    silent: true,
                    lineStyle: { color: '#ffaa00', type: 'dashed' },
                    data: [{ yAxis: thresholds.humidity, name: '阈值' }],
                    label: { color: '#ffaa00', formatter: '阈值 {c}%' }
                }
            }
        ]
    };
    charts.tempHumidity.setOption(option);
}

function updateCh2oPm25Chart(data) {
    const option = {
        backgroundColor: 'transparent',
        tooltip: {
            trigger: 'axis',
            backgroundColor: 'rgba(26, 26, 46, 0.9)',
            borderColor: 'rgba(255, 255, 255, 0.1)',
            textStyle: { color: '#fff' }
        },
        legend: {
            data: ['甲醛', 'PM2.5'],
            textStyle: { color: '#8892b0' },
            top: 0
        },
        grid: {
            left: '3%',
            right: '4%',
            bottom: '3%',
            top: '15%',
            containLabel: true
        },
        xAxis: {
            type: 'category',
            boundaryGap: false,
            data: data.timestamps,
            axisLine: { lineStyle: { color: 'rgba(255,255,255,0.1)' } },
            axisLabel: { color: '#8892b0', rotate: 45 }
        },
        yAxis: [
            {
                type: 'value',
                name: '甲醛 (mg/m³)',
                position: 'left',
                axisLine: { lineStyle: { color: 'rgba(255,255,255,0.1)' } },
                axisLabel: { color: '#8892b0' },
                splitLine: { lineStyle: { color: 'rgba(255,255,255,0.05)' } }
            },
            {
                type: 'value',
                name: 'PM2.5 (μg/m³)',
                position: 'right',
                axisLine: { lineStyle: { color: 'rgba(255,255,255,0.1)' } },
                axisLabel: { color: '#8892b0' },
                splitLine: { show: false }
            }
        ],
        series: [
            {
                name: '甲醛',
                type: 'line',
                smooth: true,
                data: data.ch2os,
                lineStyle: { color: '#ffa94d', width: 2 },
                areaStyle: {
                    color: new echarts.graphic.LinearGradient(0, 0, 0, 1, [
                        { offset: 0, color: 'rgba(255, 169, 77, 0.3)' },
                        { offset: 1, color: 'rgba(255, 169, 77, 0.01)' }
                    ])
                },
                markLine: {
                    silent: true,
                    lineStyle: { color: '#ffaa00', type: 'dashed' },
                    data: [{ yAxis: thresholds.ch2o, name: '阈值' }],
                    label: { color: '#ffaa00', formatter: '阈值 {c}' }
                }
            },
            {
                name: 'PM2.5',
                type: 'line',
                smooth: true,
                yAxisIndex: 1,
                data: data.pm25s,
                lineStyle: { color: '#9775fa', width: 2 },
                areaStyle: {
                    color: new echarts.graphic.LinearGradient(0, 0, 0, 1, [
                        { offset: 0, color: 'rgba(151, 117, 250, 0.3)' },
                        { offset: 1, color: 'rgba(151, 117, 250, 0.01)' }
                    ])
                },
                markLine: {
                    silent: true,
                    lineStyle: { color: '#ffaa00', type: 'dashed' },
                    data: [{ yAxis: thresholds.pm25, name: '阈值' }],
                    label: { color: '#ffaa00', formatter: '阈值 {c}' }
                }
            }
        ]
    };
    charts.ch2oPm25.setOption(option);
}

function updateCompositeChart(data) {
    const option = {
        backgroundColor: 'transparent',
        tooltip: {
            trigger: 'axis',
            backgroundColor: 'rgba(26, 26, 46, 0.9)',
            borderColor: 'rgba(255, 255, 255, 0.1)',
            textStyle: { color: '#fff' }
        },
        legend: {
            data: ['温度(标准化)', '湿度(标准化)', '甲醛(标准化)', 'PM2.5(标准化)'],
            textStyle: { color: '#8892b0' },
            top: 0
        },
        grid: {
            left: '3%',
            right: '4%',
            bottom: '3%',
            top: '12%',
            containLabel: true
        },
        xAxis: {
            type: 'category',
            boundaryGap: false,
            data: data.timestamps,
            axisLine: { lineStyle: { color: 'rgba(255,255,255,0.1)' } },
            axisLabel: { color: '#8892b0', rotate: 45 }
        },
        yAxis: {
            type: 'value',
            name: '标准化值',
            axisLine: { lineStyle: { color: 'rgba(255,255,255,0.1)' } },
            axisLabel: { color: '#8892b0' },
            splitLine: { lineStyle: { color: 'rgba(255,255,255,0.05)' } }
        },
        series: [
            {
                name: '温度(标准化)',
                type: 'line',
                smooth: true,
                data: normalizeData(data.temperatures),
                lineStyle: { color: '#ff6b6b', width: 2 },
                symbol: 'circle',
                symbolSize: 6
            },
            {
                name: '湿度(标准化)',
                type: 'line',
                smooth: true,
                data: normalizeData(data.humidities),
                lineStyle: { color: '#4ecdc4', width: 2 },
                symbol: 'circle',
                symbolSize: 6
            },
            {
                name: '甲醛(标准化)',
                type: 'line',
                smooth: true,
                data: normalizeData(data.ch2os),
                lineStyle: { color: '#ffa94d', width: 2 },
                symbol: 'circle',
                symbolSize: 6
            },
            {
                name: 'PM2.5(标准化)',
                type: 'line',
                smooth: true,
                data: normalizeData(data.pm25s),
                lineStyle: { color: '#9775fa', width: 2 },
                symbol: 'circle',
                symbolSize: 6
            }
        ]
    };
    charts.composite.setOption(option);
}

function normalizeData(data) {
    if (!data || data.length === 0) return [];
    const min = Math.min(...data);
    const max = Math.max(...data);
    if (max === min) return data.map(() => 0.5);
    return data.map(v => (v - min) / (max - min));
}

async function fetchThresholds() {
    try {
        const response = await fetch(`${API_BASE}/api/thresholds`);
        if (response.ok) {
            thresholds = await response.json();
            document.getElementById('tempThreshold').textContent = thresholds.temperature + '°C';
            document.getElementById('humidityThreshold').textContent = thresholds.humidity + '%';
            document.getElementById('ch2oThreshold').textContent = thresholds.ch2o + 'mg/m³';
            document.getElementById('pm25Threshold').textContent = thresholds.pm25 + 'μg/m³';
        }
    } catch (error) {
        console.error('Failed to fetch thresholds:', error);
    }
}

async function fetchLatestData() {
    try {
        const response = await fetch(`${API_BASE}/api/data/latest`);
        if (response.ok) {
            const data = await response.json();
            updateDashboard(data);
            updateConnectionStatus(true);
            document.getElementById('lastUpdate').textContent = data.timestamp;
        } else {
            updateConnectionStatus(false);
        }
    } catch (error) {
        console.error('Failed to fetch latest data:', error);
        updateConnectionStatus(false);
    }
}

function updateDashboard(data) {
    document.getElementById('tempValue').textContent = data.temperature?.toFixed(1) || '--';
    document.getElementById('humidityValue').textContent = data.humidity?.toFixed(1) || '--';
    document.getElementById('ch2oValue').textContent = data.ch2o?.toFixed(3) || '--';
    document.getElementById('pm25Value').textContent = data.pm25?.toFixed(1) || '--';
    
    checkAndSetAlarm('tempCard', 'tempValue', data.temperature, thresholds.temperature);
    checkAndSetAlarm('humidityCard', 'humidityValue', data.humidity, thresholds.humidity);
    checkAndSetAlarm('ch2oCard', 'ch2oValue', data.ch2o, thresholds.ch2o);
    checkAndSetAlarm('pm25Card', 'pm25Value', data.pm25, thresholds.pm25);
}

function checkAndSetAlarm(cardId, valueId, value, threshold) {
    const card = document.getElementById(cardId);
    const valueEl = document.getElementById(valueId);
    
    if (value > threshold) {
        card.classList.add('alarm');
        valueEl.style.webkitTextFillColor = '#ff4444';
    } else {
        card.classList.remove('alarm');
        valueEl.style.webkitTextFillColor = 'transparent';
    }
}

async function fetchHistoryData(hours = 24) {
    try {
        const response = await fetch(`${API_BASE}/api/data/history?hours=${hours}`);
        if (response.ok) {
            const data = await response.json();
            processAndUpdateCharts(data);
        }
    } catch (error) {
        console.error('Failed to fetch history data:', error);
    }
}

function processAndUpdateCharts(data) {
    const processed = {
        timestamps: [],
        temperatures: [],
        humidities: [],
        ch2os: [],
        pm25s: []
    };
    
    data.forEach(item => {
        const time = item.timestamp.split(' ')[1]?.substring(0, 5) || item.timestamp;
        processed.timestamps.push(time);
        processed.temperatures.push(item.temperature);
        processed.humidities.push(item.humidity);
        processed.ch2os.push(item.ch2o);
        processed.pm25s.push(item.pm25);
    });
    
    if (processed.timestamps.length > 0) {
        updateTempHumidityChart(processed);
        updateCh2oPm25Chart(processed);
        updateCompositeChart(processed);
    }
}

async function fetchStats(hours = 24) {
    try {
        const response = await fetch(`${API_BASE}/api/stats?hours=${hours}`);
        if (response.ok) {
            const stats = await response.json();
            document.getElementById('avgTemp').textContent = `${stats.temperature.avg || '--'} °C`;
            document.getElementById('avgHumidity').textContent = `${stats.humidity.avg || '--'} %`;
            document.getElementById('avgCh2o').textContent = `${stats.ch2o.avg || '--'} mg/m³`;
            document.getElementById('avgPm25').textContent = `${stats.pm25.avg || '--'} μg/m³`;
        }
    } catch (error) {
        console.error('Failed to fetch stats:', error);
    }
}

async function fetchAlerts(hours = 24) {
    try {
        const response = await fetch(`${API_BASE}/api/alerts?hours=${hours}`);
        if (response.ok) {
            const alerts = await response.json();
            updateAlertsList(alerts);
        }
    } catch (error) {
        console.error('Failed to fetch alerts:', error);
    }
}

function updateAlertsList(alerts) {
    const listEl = document.getElementById('alertsList');
    const countEl = document.getElementById('alertsCount');
    
    countEl.textContent = `${alerts.length} 条`;
    
    if (alerts.length === 0) {
        listEl.innerHTML = '<div class="no-alerts">暂无报警记录</div>';
        return;
    }
    
    listEl.innerHTML = alerts.map(alert => `
        <div class="alert-item">
            <div class="alert-info">
                <div class="alert-message">${alert.message}</div>
                <div class="alert-time">${alert.timestamp}</div>
            </div>
            <span class="alert-type ${alert.alert_type}">${getAlertTypeName(alert.alert_type)}</span>
        </div>
    `).join('');
}

function getAlertTypeName(type) {
    const names = {
        temperature: '温度',
        humidity: '湿度',
        ch2o: '甲醛',
        pm25: 'PM2.5'
    };
    return names[type] || type;
}

function updateConnectionStatus(connected) {
    const dot = document.getElementById('statusDot');
    const status = document.getElementById('connectionStatus');
    
    if (connected) {
        dot.classList.add('connected');
        status.textContent = '已连接';
    } else {
        dot.classList.remove('connected');
        status.textContent = '连接断开';
    }
}

async function fetchCompareData(start1, end1, start2, end2) {
    try {
        const [data1, data2] = await Promise.all([
            fetch(`${API_BASE}/api/data/range?start=${encodeURIComponent(start1)}&end=${encodeURIComponent(end1)}`),
            fetch(`${API_BASE}/api/data/range?start=${encodeURIComponent(start2)}&end=${encodeURIComponent(end2)}`)
        ]);
        
        const results1 = await data1.json();
        const results2 = await data2.json();
        
        showCompareResults(results1, results2, start1, end1, start2, end2);
    } catch (error) {
        console.error('Failed to fetch compare data:', error);
        alert('获取对比数据失败');
    }
}

function showCompareResults(data1, data2, start1, end1, start2, end2) {
    const stats1 = calculateStats(data1);
    const stats2 = calculateStats(data2);
    
    const modal = document.createElement('div');
    modal.style.cssText = `
        position: fixed;
        top: 0;
        left: 0;
        right: 0;
        bottom: 0;
        background: rgba(0, 0, 0, 0.8);
        display: flex;
        justify-content: center;
        align-items: center;
        z-index: 9999;
    `;
    
    modal.innerHTML = `
        <div style="background: #1a1a2e; padding: 30px; border-radius: 20px; max-width: 800px; width: 90%; max-height: 80vh; overflow-y: auto;">
            <div style="display: flex; justify-content: space-between; align-items: center; margin-bottom: 20px;">
                <h2 style="color: #00d9ff; margin: 0;">时段对比分析</h2>
                <button onclick="this.parentElement.parentElement.parentElement.remove()" style="background: #ff4444;">关闭</button>
            </div>
            <div style="display: grid; grid-template-columns: 1fr 1fr; gap: 20px;">
                <div style="background: rgba(255,255,255,0.05); padding: 20px; border-radius: 15px;">
                    <h3 style="color: #4ecdc4; margin-bottom: 15px;">时段1: ${start1} ~ ${end1}</h3>
                    <p style="color: #8892b0; margin: 10px 0;">平均温度: <span style="color: #00d9ff;">${stats1.avgTemp}°C</span></p>
                    <p style="color: #8892b0; margin: 10px 0;">平均湿度: <span style="color: #00d9ff;">${stats1.avgHumidity}%</span></p>
                    <p style="color: #8892b0; margin: 10px 0;">平均甲醛: <span style="color: #00d9ff;">${stats1.avgCh2o}mg/m³</span></p>
                    <p style="color: #8892b0; margin: 10px 0;">平均PM2.5: <span style="color: #00d9ff;">${stats1.avgPm25}μg/m³</span></p>
                    <p style="color: #8892b0; margin: 10px 0;">数据点数: <span style="color: #00d9ff;">${stats1.count}</span></p>
                </div>
                <div style="background: rgba(255,255,255,0.05); padding: 20px; border-radius: 15px;">
                    <h3 style="color: #9775fa; margin-bottom: 15px;">时段2: ${start2} ~ ${end2}</h3>
                    <p style="color: #8892b0; margin: 10px 0;">平均温度: <span style="color: #00d9ff;">${stats2.avgTemp}°C</span></p>
                    <p style="color: #8892b0; margin: 10px 0;">平均湿度: <span style="color: #00d9ff;">${stats2.avgHumidity}%</span></p>
                    <p style="color: #8892b0; margin: 10px 0;">平均甲醛: <span style="color: #00d9ff;">${stats2.avgCh2o}mg/m³</span></p>
                    <p style="color: #8892b0; margin: 10px 0;">平均PM2.5: <span style="color: #00d9ff;">${stats2.avgPm25}μg/m³</span></p>
                    <p style="color: #8892b0; margin: 10px 0;">数据点数: <span style="color: #00d9ff;">${stats2.count}</span></p>
                </div>
            </div>
        </div>
    `;
    
    document.body.appendChild(modal);
}

function calculateStats(data) {
    if (!data || data.length === 0) {
        return {
            avgTemp: '--',
            avgHumidity: '--',
            avgCh2o: '--',
            avgPm25: '--',
            count: 0
        };
    }
    
    const sum = { temp: 0, humidity: 0, ch2o: 0, pm25: 0 };
    data.forEach(item => {
        sum.temp += item.temperature;
        sum.humidity += item.humidity;
        sum.ch2o += item.ch2o;
        sum.pm25 += item.pm25;
    });
    
    return {
        avgTemp: (sum.temp / data.length).toFixed(2),
        avgHumidity: (sum.humidity / data.length).toFixed(2),
        avgCh2o: (sum.ch2o / data.length).toFixed(4),
        avgPm25: (sum.pm25 / data.length).toFixed(2),
        count: data.length
    };
}

function refreshAllData() {
    fetchLatestData();
    fetchHistoryData(currentTimeRange);
    fetchStats(currentTimeRange);
    fetchAlerts(currentTimeRange);
}

function setupRefreshTimer() {
    if (refreshTimer) {
        clearInterval(refreshTimer);
    }
    
    const interval = parseInt(document.getElementById('refreshInterval').value);
    refreshTimer = setInterval(refreshAllData, interval);
}

function setupEventListeners() {
    document.getElementById('timeRange').addEventListener('change', (e) => {
        currentTimeRange = parseInt(e.target.value);
        fetchHistoryData(currentTimeRange);
        fetchStats(currentTimeRange);
        fetchAlerts(currentTimeRange);
    });
    
    document.getElementById('refreshInterval').addEventListener('change', () => {
        setupRefreshTimer();
    });
    
    document.getElementById('compareBtn').addEventListener('click', () => {
        const start1 = document.getElementById('compareStart1').value;
        const end1 = document.getElementById('compareEnd1').value;
        const start2 = document.getElementById('compareStart2').value;
        const end2 = document.getElementById('compareEnd2').value;
        
        if (!start1 || !end1 || !start2 || !end2) {
            alert('请选择完整的对比时段');
            return;
        }
        
        const formattedStart1 = start1.replace('T', ' ') + ':00';
        const formattedEnd1 = end1.replace('T', ' ') + ':00';
        const formattedStart2 = start2.replace('T', ' ') + ':00';
        const formattedEnd2 = end2.replace('T', ' ') + ':00';
        
        fetchCompareData(formattedStart1, formattedEnd1, formattedStart2, formattedEnd2);
    });
}

function init() {
    initCharts();
    fetchThresholds();
    refreshAllData();
    setupRefreshTimer();
    setupEventListeners();
}

document.addEventListener('DOMContentLoaded', init);

from flask import Flask, request, jsonify, render_template
from flask_cors import CORS
from flask_sqlalchemy import SQLAlchemy
from datetime import datetime, timedelta
from config import Config

db = SQLAlchemy()

def create_app():
    app = Flask(__name__, 
                static_folder='../frontend/static',
                template_folder='../frontend')
    app.config.from_object(Config)
    
    CORS(app)
    db.init_app(app)
    
    with app.app_context():
        db.create_all()
    
    return app

app = create_app()

from models import AirQualityData, AlertRecord

@app.route('/')
def index():
    return render_template('index.html')

@app.route('/api/data', methods=['POST'])
def receive_data():
    try:
        data = request.get_json()
        
        temperature = data.get('temperature')
        humidity = data.get('humidity')
        ch2o = data.get('ch2o')
        pm25 = data.get('pm25')
        
        if None in [temperature, humidity, ch2o, pm25]:
            return jsonify({'error': 'Missing required fields'}), 400
        
        new_data = AirQualityData(
            temperature=temperature,
            humidity=humidity,
            ch2o=ch2o,
            pm25=pm25
        )
        db.session.add(new_data)
        
        alerts = []
        if temperature > app.config['TEMP_THRESHOLD']:
            alert = AlertRecord(
                alert_type='temperature',
                value=temperature,
                threshold=app.config['TEMP_THRESHOLD'],
                message=f'温度超标: {temperature}°C > {app.config["TEMP_THRESHOLD"]}°C'
            )
            db.session.add(alert)
            alerts.append(alert.to_dict())
        
        if humidity > app.config['HUMIDITY_THRESHOLD']:
            alert = AlertRecord(
                alert_type='humidity',
                value=humidity,
                threshold=app.config['HUMIDITY_THRESHOLD'],
                message=f'湿度超标: {humidity}% > {app.config["HUMIDITY_THRESHOLD"]}%'
            )
            db.session.add(alert)
            alerts.append(alert.to_dict())
        
        if ch2o > app.config['CH2O_THRESHOLD']:
            alert = AlertRecord(
                alert_type='ch2o',
                value=ch2o,
                threshold=app.config['CH2O_THRESHOLD'],
                message=f'甲醛超标: {ch2o}mg/m³ > {app.config["CH2O_THRESHOLD"]}mg/m³'
            )
            db.session.add(alert)
            alerts.append(alert.to_dict())
        
        if pm25 > app.config['PM25_THRESHOLD']:
            alert = AlertRecord(
                alert_type='pm25',
                value=pm25,
                threshold=app.config['PM25_THRESHOLD'],
                message=f'PM2.5超标: {pm25}μg/m³ > {app.config["PM25_THRESHOLD"]}μg/m³'
            )
            db.session.add(alert)
            alerts.append(alert.to_dict())
        
        db.session.commit()
        
        return jsonify({
            'success': True,
            'message': 'Data received successfully',
            'alerts': alerts
        }), 200
        
    except Exception as e:
        db.session.rollback()
        return jsonify({'error': str(e)}), 500

@app.route('/api/data/latest', methods=['GET'])
def get_latest_data():
    latest = AirQualityData.query.order_by(AirQualityData.id.desc()).first()
    if latest:
        return jsonify(latest.to_dict())
    return jsonify({'error': 'No data found'}), 404

@app.route('/api/data/history', methods=['GET'])
def get_history_data():
    hours = request.args.get('hours', 24, type=int)
    limit = request.args.get('limit', 100, type=int)
    
    time_threshold = datetime.utcnow() - timedelta(hours=hours)
    
    data = AirQualityData.query.filter(
        AirQualityData.timestamp >= time_threshold
    ).order_by(AirQualityData.timestamp.asc()).limit(limit).all()
    
    return jsonify([d.to_dict() for d in data])

@app.route('/api/data/range', methods=['GET'])
def get_range_data():
    start_date = request.args.get('start')
    end_date = request.args.get('end')
    
    if not start_date or not end_date:
        return jsonify({'error': 'Start and end dates required'}), 400
    
    try:
        start = datetime.strptime(start_date, '%Y-%m-%d %H:%M:%S')
        end = datetime.strptime(end_date, '%Y-%m-%d %H:%M:%S')
    except ValueError:
        return jsonify({'error': 'Invalid date format. Use YYYY-MM-DD HH:MM:SS'}), 400
    
    data = AirQualityData.query.filter(
        AirQualityData.timestamp >= start,
        AirQualityData.timestamp <= end
    ).order_by(AirQualityData.timestamp.asc()).all()
    
    return jsonify([d.to_dict() for d in data])

@app.route('/api/alerts', methods=['GET'])
def get_alerts():
    hours = request.args.get('hours', 24, type=int)
    time_threshold = datetime.utcnow() - timedelta(hours=hours)
    
    alerts = AlertRecord.query.filter(
        AlertRecord.timestamp >= time_threshold
    ).order_by(AlertRecord.timestamp.desc()).limit(50).all()
    
    return jsonify([a.to_dict() for a in alerts])

@app.route('/api/stats', methods=['GET'])
def get_stats():
    hours = request.args.get('hours', 24, type=int)
    time_threshold = datetime.utcnow() - timedelta(hours=hours)
    
    from sqlalchemy import func
    
    stats = db.session.query(
        func.avg(AirQualityData.temperature).label('avg_temp'),
        func.max(AirQualityData.temperature).label('max_temp'),
        func.min(AirQualityData.temperature).label('min_temp'),
        func.avg(AirQualityData.humidity).label('avg_humidity'),
        func.max(AirQualityData.humidity).label('max_humidity'),
        func.min(AirQualityData.humidity).label('min_humidity'),
        func.avg(AirQualityData.ch2o).label('avg_ch2o'),
        func.max(AirQualityData.ch2o).label('max_ch2o'),
        func.min(AirQualityData.ch2o).label('min_ch2o'),
        func.avg(AirQualityData.pm25).label('avg_pm25'),
        func.max(AirQualityData.pm25).label('max_pm25'),
        func.min(AirQualityData.pm25).label('min_pm25')
    ).filter(AirQualityData.timestamp >= time_threshold).first()
    
    return jsonify({
        'period_hours': hours,
        'temperature': {
            'avg': round(stats.avg_temp, 2) if stats.avg_temp else None,
            'max': stats.max_temp,
            'min': stats.min_temp
        },
        'humidity': {
            'avg': round(stats.avg_humidity, 2) if stats.avg_humidity else None,
            'max': stats.max_humidity,
            'min': stats.min_humidity
        },
        'ch2o': {
            'avg': round(stats.avg_ch2o, 4) if stats.avg_ch2o else None,
            'max': stats.max_ch2o,
            'min': stats.min_ch2o
        },
        'pm25': {
            'avg': round(stats.avg_pm25, 2) if stats.avg_pm25 else None,
            'max': stats.max_pm25,
            'min': stats.min_pm25
        }
    })

@app.route('/api/thresholds', methods=['GET'])
def get_thresholds():
    return jsonify({
        'temperature': app.config['TEMP_THRESHOLD'],
        'humidity': app.config['HUMIDITY_THRESHOLD'],
        'ch2o': app.config['CH2O_THRESHOLD'],
        'pm25': app.config['PM25_THRESHOLD']
    })

if __name__ == '__main__':
    app.run(host='0.0.0.0', port=5000, debug=True)

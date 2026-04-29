import os

basedir = os.path.abspath(os.path.dirname(__file__))

class Config:
    SECRET_KEY = os.environ.get('SECRET_KEY') or 'air-quality-monitor-secret-key'
    SQLALCHEMY_DATABASE_URI = os.environ.get('DATABASE_URL') or \
        'sqlite:///' + os.path.join(basedir, 'air_quality.db')
    SQLALCHEMY_TRACK_MODIFICATIONS = False
    
    TEMP_THRESHOLD = 35.0
    HUMIDITY_THRESHOLD = 80.0
    CH2O_THRESHOLD = 0.08
    PM25_THRESHOLD = 75.0

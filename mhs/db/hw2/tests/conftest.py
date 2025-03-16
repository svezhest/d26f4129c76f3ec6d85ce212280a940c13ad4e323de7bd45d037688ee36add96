import os
import time
import uuid
from datetime import date, timedelta

import pytest
import requests


@pytest.fixture(scope="session")
def base_url() -> str:
    """
    Базовый URL сервиса.
    Можно переопределить через переменную окружения API_BASE_URL,
    по умолчанию используется http://localhost:8080.
    """
    return os.getenv("API_BASE_URL", "http://localhost:8080")


@pytest.fixture(scope="session")
def client(base_url: str) -> requests.Session:
    """
    Общий HTTP-клиент для всех тестов.
    Заодно пытается дождаться готовности сервиса.
    """
    session = requests.Session()

    # Простейший механизм ожидания старта сервиса
    timeout_seconds = 30
    deadline = time.time() + timeout_seconds

    while time.time() < deadline:
        try:
            resp = session.get(f"{base_url}/users", timeout=2)
            # Ожидаем любой "нормальный" HTTP-ответ (200/4xx), а не ошибку сети
            if resp.status_code < 500:
                break
        except Exception:
            # Сервис ещё не поднялся или не отвечает
            time.sleep(1)
        else:
            time.sleep(1)

    return session


@pytest.fixture
def unique_email() -> str:
    """
    Генерирует уникальный email, чтобы не ловить конфликт уникальности.
    """
    return f"test_{uuid.uuid4().hex}@example.com"


@pytest.fixture
def today() -> date:
    return date.today()


@pytest.fixture
def past_dates(today):
    """
    Пара дат для завершённого бронирования (в прошлом).
    """
    check_in = today - timedelta(days=10)
    check_out = today - timedelta(days=5)
    return check_in.isoformat(), check_out.isoformat()

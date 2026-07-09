import pytest

@pytest.fixture
def user_body():
    def _body(username: str = "test_body"):
        return {"username": username}
    return _body

@pytest.fixture
def habit_body():
    def _body(user_id: int = 1, name: str = "Тестовая привычка", start_date: str = "2026-07-01"):
        return {
            "user_id": user_id,
            "name": name,
            "start_date": start_date
        }
    return _body

@pytest.fixture
def entry_body():
    def _body(entry_date: str = "2026-07-09"):
        return {"entry_date": entry_date}
    return _body

@pytest.fixture
def update_habit_body():
    def _body(name: str = "Обновлённая привычка", start_date: str = "2026-07-15"):
        return {
            "name": name,
            "start_date": start_date
        }
    return _body
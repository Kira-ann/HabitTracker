import pytest
import requests
from config import USERS, HABITS, user_habits, delete_user, delete_habit, habit_entries
from Models import OnePerson, Habit, EntryHabits
from Fixture import user_body, habit_body

usernames = ["Svetlana", "Borya", "Viktor", "Galina"]

@pytest.fixture(scope="session")
def created_users():
    created = []
    for name in usernames:
        response = requests.post(USERS, json={"username": name})
        if response.status_code == 201:
            created.append(name)

    yield created

    for name in created:
        url = delete_user(name)
        requests.delete(url)


class TestForUsers:

    def test_get_users(self, created_users):
        response = requests.get(USERS)
        assert response.status_code == 200
        assert response.headers.get("Content-Type") == "application/json"

        data = [OnePerson(**item) for item in response.json()]
        assert isinstance(data, list)

        for user in data:
            assert isinstance(user, OnePerson)
            assert user.id >= 1
            assert user.username

    @pytest.mark.parametrize("username", usernames)
    def test_get_user_by_username(self, username):
        url = f"{USERS}/{username}"
        response = requests.get(url)
        assert response.status_code == 200

        user = OnePerson(**response.json())
        assert user.username == username

    def test_get_user_by_username_not_found(self):
        url = f"{USERS}/Пользователь_которого_точно_нет"
        response = requests.get(url)
        assert response.status_code == 404

    def test_create_user(self, user_body):
        body = user_body()
        response = requests.post(USERS, json=body)
        assert response.status_code == 201
        assert response.headers.get("Content-Type") == "application/json"

        user = OnePerson(**response.json())
        assert user.username == body["username"]
        assert user.id >= 1

        url = delete_user(body["username"])
        delete_response = requests.delete(url)
        assert delete_response.status_code == 200

    def test_create_user_with_custom_name(self, user_body):
        username = "test_name"
        body = user_body(username=username)
        response = requests.post(USERS, json=body)
        assert response.status_code == 201

        user = OnePerson(**response.json())
        assert user.username == username

        url = delete_user(username)
        delete_response = requests.delete(url)
        assert delete_response.status_code == 200

    def test_create_user_empty_username(self, user_body):
        body = user_body(username="")
        response = requests.post(USERS, json=body)
        assert response.status_code == 400

    def test_create_user_missing_username(self):
        body = {}
        response = requests.post(USERS, json=body)
        assert response.status_code == 400

    def test_create_user_duplicate(self, user_body):
        body = user_body(username="Svetlana")
        requests.post(USERS, json=body)

        response = requests.post(USERS, json=body)
        assert response.status_code == 400 or response.status_code == 409

class TestForHabits:

    @pytest.fixture(scope="class")
    @classmethod
    def test_user_for_habits(cls):
        response = requests.post(USERS, json={"username": "habits_test_user"})
        assert response.status_code == 201
        user_id = response.json()["id"]

        yield user_id

        url = delete_user("habits_test_user")
        requests.delete(url)

    def test_get_user_habits(self, created_users, test_user_for_habits):
        user_id = test_user_for_habits

        habits_data = [
            {"user_id": user_id, "name": "Morning Run", "start_date": "2026-07-01"},
            {"user_id": user_id, "name": "Read Books", "start_date": "2026-07-01"},
            {"user_id": user_id, "name": "Meditation", "start_date": "2026-07-01"}
        ]

        created = []
        for data in habits_data:
            response = requests.post(HABITS, json=data)
            if response.status_code == 201:
                created.append(response.json())

        url = user_habits(user_id)
        response = requests.get(url)
        assert response.status_code == 200
        assert response.headers.get("Content-Type") == "application/json"

        data = [Habit(**item) for item in response.json()]
        assert isinstance(data, list)
        assert len(data) >= len(created)

        for habit in data:
            assert isinstance(habit, Habit)
            assert habit.id >= 1
            assert habit.user_id == user_id
            assert habit.name
            assert habit.start_date

        for habit in created:
            url = delete_habit(habit["id"])
            requests.delete(url)

    def test_create_habit(self, habit_body, test_user_for_habits):
        body = habit_body(user_id=test_user_for_habits)
        response = requests.post(HABITS, json=body)
        assert response.status_code == 201
        assert response.headers.get("Content-Type") == "application/json"

        habit = Habit(**response.json())
        assert habit.name == body["name"]
        assert habit.user_id == body["user_id"]
        assert habit.start_date == body["start_date"]
        assert habit.id >= 1

        url = delete_habit(habit.id)
        delete_response = requests.delete(url)
        assert delete_response.status_code == 200

    def test_create_habit_with_custom_name(self, habit_body, test_user_for_habits):
        body = habit_body(user_id=test_user_for_habits, name="Custom Habit Name")
        response = requests.post(HABITS, json=body)
        assert response.status_code == 201

        habit = Habit(**response.json())
        assert habit.name == "Custom Habit Name"

        url = delete_habit(habit.id)
        delete_response = requests.delete(url)
        assert delete_response.status_code == 200

    def test_create_habit_empty_name(self, habit_body):
        body = habit_body(name="")
        response = requests.post(HABITS, json=body)
        assert response.status_code == 400

    def test_create_habit_missing_user_id(self):
        body = {"name": "Test Habit", "start_date": "2026-07-01"}
        response = requests.post(HABITS, json=body)
        assert response.status_code == 400

    def test_create_habit_missing_start_date(self):
        body = {"user_id": 1, "name": "Test Habit"}
        response = requests.post(HABITS, json=body)
        assert response.status_code == 400

    def test_create_habit_invalid_user(self, habit_body):
        body = habit_body(user_id=9999)
        response = requests.post(HABITS, json=body)
        assert response.status_code == 404 or response.status_code == 400

    def test_get_habits_for_new_user(self, created_users):
        username = "no_habits_user"
        user_response = requests.post(USERS, json={"username": username})
        assert user_response.status_code == 201
        user_id = user_response.json()["id"]

        url = user_habits(user_id)
        response = requests.get(url)
        assert response.status_code == 200

        data = [Habit(**item) for item in response.json()]
        assert isinstance(data, list)
        assert len(data) == 0

        delete_url = delete_user(username)
        requests.delete(delete_url)

class TestForEntries:

    @pytest.fixture(scope="class")
    @classmethod
    def test_user(cls):
        response = requests.post(USERS, json={"username": "entries_test_user"})
        assert response.status_code == 201
        user_id = response.json()["id"]
        yield user_id
        url = delete_user("entries_test_user")
        requests.delete(url)

    def test_get_habit_entries(self, test_user):
        habit_body = {"user_id": test_user, "name": "Entries Test Habit", "start_date": "2026-07-01"}
        habit_response = requests.post(HABITS, json=habit_body)
        assert habit_response.status_code == 201
        habit = Habit(**habit_response.json())
        habit_id = habit.id

        entry_data = {"entry_date": "2026-07-10"}
        post_resp = requests.post(habit_entries(habit_id), json=entry_data)
        assert post_resp.status_code == 201

        get_resp = requests.get(habit_entries(habit_id))
        assert get_resp.status_code == 200
        assert get_resp.headers.get("Content-Type") == "application/json"

        entries = [EntryHabits(**item) for item in get_resp.json()]
        assert isinstance(entries, list)
        assert len(entries) >= 1
        assert entries[0].habit_id == habit_id
        assert entries[0].entry_date == entry_data["entry_date"]
        assert entries[0].done is True

        delete_habit_url = delete_habit(habit_id)
        requests.delete(delete_habit_url)

    def test_create_habit_entry(self, test_user):
        habit_body = {"user_id": test_user, "name": "Create Entry Test", "start_date": "2026-07-01"}
        habit_response = requests.post(HABITS, json=habit_body)
        assert habit_response.status_code == 201
        habit = Habit(**habit_response.json())
        habit_id = habit.id

        entry_data = {"entry_date": "2026-07-11"}
        post_resp = requests.post(habit_entries(habit_id), json=entry_data)
        assert post_resp.status_code == 201

        entry = EntryHabits(**post_resp.json())
        assert entry.habit_id == habit_id
        assert entry.entry_date == entry_data["entry_date"]
        assert entry.done is True

        delete_habit_url = delete_habit(habit_id)
        requests.delete(delete_habit_url)

    def test_toggle_habit_entry(self, test_user):
        habit_body = {"user_id": test_user, "name": "Toggle Entry Test", "start_date": "2026-07-01"}
        habit_response = requests.post(HABITS, json=habit_body)
        assert habit_response.status_code == 201
        habit = Habit(**habit_response.json())
        habit_id = habit.id

        entry_date = "2026-07-12"

        post1 = requests.post(habit_entries(habit_id), json={"entry_date": entry_date})
        assert post1.status_code == 201
        entry1 = EntryHabits(**post1.json())
        assert entry1.done is True

        post2 = requests.post(habit_entries(habit_id), json={"entry_date": entry_date})
        assert post2.status_code == 201
        entry2 = EntryHabits(**post2.json())
        assert entry2.done is False

        delete_habit_url = delete_habit(habit_id)
        requests.delete(delete_habit_url)

    def test_create_entry_invalid_habit(self):
        entry_data = {"entry_date": "2026-07-10"}
        response = requests.post(habit_entries(99999), json=entry_data)
        assert response.status_code in (400, 404)

    def test_create_entry_missing_date(self, test_user):
        habit_body = {"user_id": test_user, "name": "Missing Date Test", "start_date": "2026-07-01"}
        habit_response = requests.post(HABITS, json=habit_body)
        assert habit_response.status_code == 201
        habit = Habit(**habit_response.json())
        habit_id = habit.id

        response = requests.post(habit_entries(habit_id), json={})
        assert response.status_code == 400

        delete_habit_url = delete_habit(habit_id)
        requests.delete(delete_habit_url)

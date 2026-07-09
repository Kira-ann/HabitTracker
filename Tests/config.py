BASE_URL = "http://localhost:8081"

USERS = f"{BASE_URL}/users"
HABITS = f"{BASE_URL}/habits"

def user_habits(user_id: int):
    return f"{BASE_URL}/users/{user_id}/habits"

def habit_entries(habit_id: int):
    return f"{BASE_URL}/habits/{habit_id}/entries"

def habit_entry(habit_id: int, entry_date: str):
    return f"{BASE_URL}/habits/{habit_id}/entries/{entry_date}"

def delete_user(username: str):
    return f"{BASE_URL}/users/{username}"

def delete_habit(habit_id: int):
    return f"{BASE_URL}/habits/{habit_id}"
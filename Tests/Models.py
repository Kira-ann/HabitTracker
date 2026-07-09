from pydantic import BaseModel, Field

class AllUsers(BaseModel):
    users: list[OnePerson]

class OnePerson(BaseModel):
    id: int = Field(ge=1)
    username: str = Field(min_length=1)

class Habit(BaseModel):
    id: int = Field(ge=1)
    user_id: int = Field(ge=1)
    name: str = Field(min_length=1)
    start_date: str = Field(min_length=1)


class EntryHabits(BaseModel):
    id: int = Field(ge=1)
    habit_id: int = Field(ge=1)
    entry_date: str = Field(min_length=10, max_length=10)
    done: bool = Field(default=False)

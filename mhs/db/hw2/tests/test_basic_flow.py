import uuid

import pytest


def test_create_and_get_user(client, base_url, unique_email):
    # Создаём пользователя с ролью host
    payload = {
        "email": unique_email,
        "fullName": "Test Host",
        "phone": "+1-555-0000",
        "roles": ["host"],
    }

    resp = client.post(f"{base_url}/users", json=payload)
    assert resp.status_code == 201, resp.text

    user = resp.json()
    assert "id" in user
    assert user["email"] == payload["email"]
    assert user["fullName"] == payload["fullName"]
    assert set(user["roles"]) == set(payload["roles"])
    assert "createdAt" in user
    assert "updatedAt" in user

    user_id = user["id"]

    # Получаем пользователя по id
    resp = client.get(f"{base_url}/users/{user_id}")
    assert resp.status_code == 200, resp.text

    user_by_id = resp.json()
    assert user_by_id["id"] == user_id
    assert user_by_id["email"] == payload["email"]

    # Проверяем, что пользователь появляется в списке пользователей
    resp = client.get(
        f"{base_url}/users",
        params={"role": "host", "limit": 50, "offset": 0},
    )
    assert resp.status_code == 200, resp.text

    body = resp.json()
    assert "data" in body
    assert "meta" in body
    assert isinstance(body["data"], list)
    assert isinstance(body["meta"], dict)

    emails = [u["email"] for u in body["data"] if "email" in u]
    assert payload["email"] in emails


def test_property_booking_review_payment_flow(
    client, base_url, unique_email, past_dates
):
    """
    Простой happy-path сценарий:

    1. Создаём host и guest.
    2. Создаём объект размещения host'а.
    3. Создаём бронирование от guest'а.
    4. Обновляем статус бронирования до finished.
    5. Создаём отзыв.
    6. Создаём платёж.
    """

    # 1. Host
    host_payload = {
        "email": unique_email,
        "fullName": "Host User",
        "phone": "+1-555-1000",
        "roles": ["host"],
    }
    resp = client.post(f"{base_url}/users", json=host_payload)
    assert resp.status_code == 201, resp.text
    host = resp.json()
    host_id = host["id"]

    # 2. Guest
    guest_email = f"guest_{uuid.uuid4().hex}@example.com"
    guest_payload = {
        "email": guest_email,
        "fullName": "Guest User",
        "phone": "+1-555-2000",
        "roles": ["guest"],
    }
    resp = client.post(f"{base_url}/users", json=guest_payload)
    assert resp.status_code == 201, resp.text
    guest = resp.json()
    guest_id = guest["id"]

    # 3. Property
    property_payload = {
        "hostId": host_id,
        "title": "Cozy Loft",
        "type": "apartment",
        "capacity": 2,
        "basePrice": 100.0,
        "currency": "USD",
        "address": {
            "city": "TestCity",
            "country": "US",
        },
        "amenities": ["wifi", "kitchen"],
    }
    resp = client.post(f"{base_url}/properties", json=property_payload)
    assert resp.status_code == 201, resp.text
    prop = resp.json()
    property_id = prop["id"]
    assert prop["hostId"] == host_id

    # Проверяем /properties/{id}
    resp = client.get(f"{base_url}/properties/{property_id}")
    assert resp.status_code == 200, resp.text
    prop_by_id = resp.json()
    assert prop_by_id["id"] == property_id

    # Проверяем /properties c фильтром по host_id
    resp = client.get(
        f"{base_url}/properties",
        params={"host_id": host_id, "limit": 50, "offset": 0},
    )
    assert resp.status_code == 200, resp.text
    body = resp.json()
    assert "data" in body and "meta" in body
    ids = [p["id"] for p in body["data"]]
    assert property_id in ids

    # 4. Booking (в прошлом)
    check_in, check_out = past_dates
    booking_payload = {
        "propertyId": property_id,
        "guestId": guest_id,
        "checkIn": check_in,
        "checkOut": check_out,
        "totalPrice": 500.0,
        "currency": "USD",
    }
    resp = client.post(f"{base_url}/bookings", json=booking_payload)
    assert resp.status_code == 201, resp.text
    booking = resp.json()
    booking_id = booking["id"]
    assert booking["propertyId"] == property_id
    assert booking["guestId"] == guest_id

    # GET /bookings/{id}
    resp = client.get(f"{base_url}/bookings/{booking_id}")
    assert resp.status_code == 200, resp.text
    booking_by_id = resp.json()
    assert booking_by_id["id"] == booking_id

    # GET /bookings?user_id=...&role=guest
    resp = client.get(
        f"{base_url}/bookings",
        params={"user_id": guest_id, "role": "guest", "limit": 50, "offset": 0},
    )
    assert resp.status_code == 200, resp.text
    body = resp.json()
    assert "data" in body and "meta" in body
    booking_ids = [b["id"] for b in body["data"]]
    assert booking_id in booking_ids

    # 5. Обновляем статус бронирования: pending -> confirmed -> finished
    for status in ("confirmed", "finished"):
        resp = client.patch(
            f"{base_url}/bookings/{booking_id}",
            json={"status": status},
        )
        assert resp.status_code == 200, resp.text
        booking = resp.json()
        assert booking["status"] == status

    # 6. Review
    review_payload = {
        "propertyId": property_id,
        "bookingId": booking_id,
        "guestId": guest_id,
        "rating": 5,
        "comment": "Great place!",
    }
    resp = client.post(f"{base_url}/reviews", json=review_payload)
    assert resp.status_code == 201, resp.text
    review = resp.json()
    review_id = review["id"]

    # GET /reviews?property_id=...
    resp = client.get(
        f"{base_url}/reviews",
        params={"property_id": property_id, "limit": 50, "offset": 0},
    )
    assert resp.status_code == 200, resp.text
    body = resp.json()
    assert "data" in body and "meta" in body
    review_ids = [r["id"] for r in body["data"]]
    assert review_id in review_ids

    # 7. Payment
    payment_payload = {
        "bookingId": booking_id,
        "amount": 500.0,
        "currency": "USD",
        "method": "card",
    }
    resp = client.post(f"{base_url}/payments", json=payment_payload)
    assert resp.status_code == 201, resp.text
    payment = resp.json()
    payment_id = payment["id"]

    # GET /payments/{id}
    resp = client.get(f"{base_url}/payments/{payment_id}")
    assert resp.status_code == 200, resp.text
    payment_by_id = resp.json()
    assert payment_by_id["id"] == payment_id

    # GET /payments?booking_id=...
    resp = client.get(
        f"{base_url}/payments",
        params={"booking_id": booking_id, "limit": 50, "offset": 0},
    )
    assert resp.status_code == 200, resp.text
    body = resp.json()
    assert "data" in body and "meta" in body
    payment_ids = [p["id"] for p in body["data"]]
    assert payment_id in payment_ids

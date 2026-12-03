#!/usr/bin/env python3
# Подписывает Ethereum-транзакцию локально.
# Использование: python3 sign.py <private_key> <to> <value_wei> <nonce> <gas_price_hex> <chain_id_hex>
import sys
from eth_account import Account
from eth_account._utils.signing import sign_transaction_dict

key, to, value, nonce, gas_price, chain_id = \
    sys.argv[1], sys.argv[2], int(sys.argv[3], 0), int(sys.argv[4], 16), int(sys.argv[5], 16), int(sys.argv[6], 16)

signed = Account.sign_transaction({
    "nonce": nonce, "gasPrice": gas_price, "gas": 21000,
    "to": to, "value": value, "data": b"", "chainId": chain_id,
}, key)

print("TX:" + signed.hash.hex())
raw = signed.raw_transaction.hex()
if raw.startswith("0x"):
    raw = raw[2:]
print("RAW:" + raw)

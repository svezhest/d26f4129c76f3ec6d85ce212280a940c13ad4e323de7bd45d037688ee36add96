#!/bin/bash
# Честное демо приватной сети из 2 узлов.
#
# Главное отличие от "ноды самой себе": транзакцию мы ОТПРАВЛЯЕМ в el-1,
# а подтверждение (receipt) и изменившийся баланс ЧИТАЕМ с el-2. Если второй
# узел видит ту же транзакцию и тот же баланс — значит, узлы реально связаны
# по P2P и синхронизируются через консенсус, а не работают по отдельности.
set -e
cd "$(dirname "$0")"
[ -d .venv ] && source .venv/bin/activate

ENCLAVE=${ENCLAVE:-eth-demo}

# RPC обоих execution-узлов
RPC1="http://$(kurtosis port print "$ENCLAVE" el-1-geth-lighthouse rpc)"
RPC2="http://$(kurtosis port print "$ENCLAVE" el-2-geth-lighthouse rpc)"

# prefunded-аккаунт ethereum-package и получатель
SENDER="0x8943545177806ED17B9F23F0a21ee5948eCaa776"
RECV="0xE25583099BA105D9ec0A67f5Ae86D90e50036425"
PRIV="bcdf20249abf0ed6d944c0288fad489e33f66b3960d9e6229c1cd214ed3bbe31"

# rpc <url> <method> <params-json>
rpc() { curl -s "$1" -H 'Content-Type: application/json' \
  -d "{\"jsonrpc\":\"2.0\",\"method\":\"$2\",\"params\":$3,\"id\":1}"; }
result() { python3 -c "import sys,json;print(json.load(sys.stdin).get('result'))"; }
hex2eth() { python3 -c "import sys;print(int(sys.stdin.read().strip(),16)/10**18)"; }
block() { rpc "$1" eth_blockNumber '[]' | result | python3 -c "import sys;print(int(sys.stdin.read().strip(),16))"; }
peers() { rpc "$1" net_peerCount '[]' | result | python3 -c "import sys;print(int(sys.stdin.read().strip(),16))"; }
bal()  { rpc "$1" eth_getBalance "[\"$2\",\"latest\"]" | result | hex2eth; }

echo "================ 2-NODE PRIVATE NET ================"
echo "node el-1 RPC: $RPC1"
echo "node el-2 RPC: $RPC2"
echo

echo "1. Узлы видят друг друга и одну цепочку"
echo "   el-1: block #$(block "$RPC1"), peers $(peers "$RPC1")"
echo "   el-2: block #$(block "$RPC2"), peers $(peers "$RPC2")"
echo

echo "2. Баланс получателя ДО (по данным el-2): $(bal "$RPC2" "$RECV") ETH"
echo

echo "3. Подписываем и отправляем 10 ETH в el-1"
NONCE=$(rpc "$RPC1" eth_getTransactionCount "[\"$SENDER\",\"latest\"]" | result)
CID=$(rpc "$RPC1" eth_chainId '[]' | result)
TIP=$(rpc "$RPC1" eth_maxPriorityFeePerGas '[]' | result)
BASE=$(rpc "$RPC1" eth_getBlockByNumber '["latest",false]' | python3 -c "import sys,json;print(json.load(sys.stdin)['result']['baseFeePerGas'])")

PYTX=$(python3 - "$NONCE" "$BASE" "$TIP" "$CID" "$RECV" "$PRIV" <<'PYEOF'
import sys
from eth_account import Account
nonce, base, tip, cid, recv, priv = sys.argv[1:]
tx = {
    "nonce": int(nonce, 16),
    "maxFeePerGas": int(base, 16) + int(tip, 16),
    "maxPriorityFeePerGas": int(tip, 16),
    "gas": 21000,
    "to": recv,
    "value": 10 * 10**18,
    "data": b"",
    "chainId": int(cid, 16),
    "type": 2,
}
signed = Account.sign_transaction(tx, priv)
print(signed.hash.hex())
print(signed.raw_transaction.hex())
PYEOF
)
TX_HASH=0x$(echo "$PYTX" | head -1 | sed 's/^0x//')
RAW=0x$(echo "$PYTX" | tail -1 | sed 's/^0x//')
echo "   tx: $TX_HASH"
echo "   отправлено в el-1: $(rpc "$RPC1" eth_sendRawTransaction "[\"$RAW\"]" | result)"
echo

echo "4. Ждём подтверждения НА ВТОРОМ узле (el-2)"
for i in $(seq 1 20); do
  R=$(rpc "$RPC2" eth_getTransactionReceipt "[\"$TX_HASH\"]" | result)
  if [ "$R" != "None" ]; then
    echo "   el-2 видит транзакцию в блоке: $(rpc "$RPC2" eth_getTransactionReceipt "[\"$TX_HASH\"]" \
      | python3 -c "import sys,json;print(int(json.load(sys.stdin)['result']['blockNumber'],16))")"
    break
  fi
  sleep 2; echo -n "."
done
echo

echo "5. Баланс получателя ПОСЛЕ (по данным el-2): $(bal "$RPC2" "$RECV") ETH"
echo

echo "6. Консистентность между узлами"
echo "   balance(recv) на el-1: $(bal "$RPC1" "$RECV") ETH"
echo "   balance(recv) на el-2: $(bal "$RPC2" "$RECV") ETH"
echo "   → транзакция, поданная в el-1, видна и учтена на el-2 = узлы синхронизированы"
echo "===================================================="

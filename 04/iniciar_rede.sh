#!/bin/bash

sysctl net.ipv4.ip_forward=1

iptables -t nat -A POSTROUTING -j MASQUERADE

echo "Rede configurada"

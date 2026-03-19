# UE5 C++ Inventory System

This project focuses on gameplay programming and inventory logic implementation in C++, including consumables, stacking behavior, equipment management, and player stat interaction.

A complete inventory and equipment system developed in Unreal Engine 5 with C++.

## Features

- Health, hunger, and thirst player needs system
- Consumable items such as medkits, food, and water
- Stackable item support with smart stack filling
- Automatic stacking into existing partial stacks before using empty slots
- Item dropping system
- Drag and drop inventory interaction
- Equipment system with dedicated gear slots
- Separate equipment categories:
  - Weapon
  - Helmet
  - Chest
  - Legs
  - Shoulders
  - Bracers
  - Boots
- Non-stackable equipment items
- Visual slot highlight feedback during drag & drop
- Equipment validation based on item type
- Dynamic armor and damage stat calculation based on equipment type and item level

## System Logic

Consumable items can stack up to their maximum stack size.  
When picking up a stackable item, the system first searches existing stacks in inventory and fills them in order before placing the remaining amount into an empty slot.

Example:  
If a medkit has a maximum stack size of 10, and the inventory already contains stacks of 3 and 9:
- the first stack is filled to 10
- then the next valid stack is filled
- if items still remain, they are placed into the first empty slot

This creates a consistent and efficient stacking behavior.

## Tech

- Unreal Engine 5
- C++
- UI drag & drop logic
- Data-driven item handling
- Equipment stat management
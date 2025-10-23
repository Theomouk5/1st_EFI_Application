# Voici mon application EFI

## 1. Ajouter le fichier OVMF.fd
```
make init
```

## 2. La Compilation
```
make
```

## 3. Le Test (elle peut être fait directement étape 2)
```
make dev
```

## Bonus. Le Nettoyage
```
make clean
```

---

## Les Dépendances
> clang 
> llvm
> qemu-system-x86_64
> ovmf
> gnu-efi
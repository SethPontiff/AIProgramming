// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/StaticMeshComponent.h"
#include "PatrolActor.generated.h"

UCLASS()
class AIPROGRAMMING_API APatrolActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	APatrolActor();

	UPROPERTY(EditAnywhere, Category = "Patrol")
	float PatrolSpeed = 300.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Patrol")
	float DetectionRange = 500.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Patrol")
	bool bIsAggressive = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Patrol")
	TArray<FVector> PatrolWaypoints;

	UFUNCTION(BlueprintCallable, Category = "Patrol")
	void StartPatrol();

private:
	UPROPERTY()
	UStaticMeshComponent* Mesh;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};

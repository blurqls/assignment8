// Fill out your copyright notice in the Description page of Project Settings.


#include "DamageActor.h"
#include  "Components/SphereComponent.h"
#include "assignment8/Public/DamageActor.h"
#include "Engine/EngineTypes.h" 

#include "Kismet/GameplayStatics.h"

ADamageActor::ADamageActor()
{
	ExplosionDelay = 1.0f;
	ExplosionRadius = 300.0f;
	ExplosionDamage = 30.0f;
	PrimaryActorTick.bCanEverTick = true;
	
	RootScene = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(RootScene);
	
	SphereCollider = CreateDefaultSubobject<USphereComponent>(TEXT("Collider"));
	SphereCollider->SetupAttachment(RootScene);
	SphereCollider->SetCollisionProfileName(TEXT("OverlapAllDyanmic"));
	
	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMesh->SetupAttachment(SphereCollider);
	StaticMesh->SetCollisionProfileName(TEXT("OverlapAll"));
	
	SphereCollider->OnComponentBeginOverlap.AddDynamic(this, &ADamageActor::OnItemOverlap);
	SphereCollider->OnComponentEndOverlap.AddDynamic(this, &ADamageActor::OnItemEndOverlap);
	
	

	
}

void ADamageActor::BeginPlay()
{
	Super::BeginPlay();
	
}

void ADamageActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ADamageActor::OnItemOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor && OtherActor->ActorHasTag("Player"))
	{
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1,
				1.0f,
				FColor::Red,
				FString::Printf(TEXT("Overlap Mine")));
		}
		
		ActivateItem(OtherActor);
	}
}

void ADamageActor::OnItemEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
}

void ADamageActor::ActivateItem(AActor* Activator)
{
	GetWorld()->GetTimerManager().SetTimer(
			ExplosionTimerHandle,
			this,
			&ADamageActor::Explode,
			ExplosionDelay,
			false
		);
}

void ADamageActor::Explode()
{
	TArray<AActor*> OverlappingActors;
	SphereCollider->GetOverlappingActors(OverlappingActors);
	
	for (AActor* Actor : OverlappingActors)
	{
		if (Actor && Actor->ActorHasTag("Player"))
		{
			
			UGameplayStatics::ApplyDamage(
				Actor,                      // 데미지를 받을 액터
				ExplosionDamage,            // 데미지 양
				nullptr,                    // 데미지를 유발한 주체 (지뢰를 설치한 캐릭터가 없으므로 nullptr)
				this,                       // 데미지를 유발한 오브젝트(지뢰)
				UDamageType::StaticClass()  // 기본 데미지 유형
			);
		}
	}
	
	// 폭발 이후 지뢰 아이템 파괴
	Destroy();
}


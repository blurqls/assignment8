#include "PointItem.h"
#include "assignment8/Public/PointItem.h"

#include "assignment8/Public/TestGameState.h"
#include "Components/SphereComponent.h"

// Sets default values
APointItem::APointItem()
{
	PrimaryActorTick.bCanEverTick = true;
	
	PointValue = 0;
	
	RootScene = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(RootScene);
	
	SphereCollider = CreateDefaultSubobject<USphereComponent>(TEXT("Collider"));
	SphereCollider->SetupAttachment(RootScene);
	SphereCollider->SetCollisionProfileName(TEXT("OverlapAllDyanmic"));
	
	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMesh->SetupAttachment(SphereCollider);
	StaticMesh->SetCollisionProfileName(TEXT("OverlapAll"));
	
	SphereCollider->OnComponentBeginOverlap.AddDynamic(this, &APointItem::OnItemOverlap);
	SphereCollider->OnComponentEndOverlap.AddDynamic(this, &APointItem::OnItemEndOverlap);

}

// Called when the game starts or when spawned
void APointItem::BeginPlay()
{
	Super::BeginPlay();
	
}

void APointItem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void APointItem::OnItemOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor && OtherActor->ActorHasTag("Player"))
	{
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Green, 
				FString::Printf(TEXT("Overlap")));
		}
		ActivateItem(OtherActor);
	}
}

void APointItem::OnItemEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
}


void APointItem::ActivateItem(AActor* Activator)
{
	if (Activator && Activator->ActorHasTag("Player"))
	{
		if (UWorld* World = GetWorld())
		{
			if (ATestGameState* GameState = World->GetGameState<ATestGameState>())
			{
				GameState->AddScore(PointValue);
				GameState->OnCoinCollected();
			}
		}
		
		Destroy();
	}
}

